// Mail's side of a message shown as a page. It runs in a world of its own,
// where the message has no scripts at all, and tells Mail what happens
// through the console.
(() => {
    "use strict";
    const say = (kind, ...values) => console.log("@WORD@" + JSON.stringify([kind, ...values]));
    const root = document.documentElement;
    const body = document.body;

    // What mail can't play or open inside itself: its own stand-in is shown.
    for (const el of document.querySelectorAll("video, audio, object, iframe, embed, frameset")) {
        const inside = [...el.childNodes];
        if (el.poster && !el.querySelector("img")) {
            const still = new Image();
            still.src = el.poster;
            still.style.maxWidth = "100%";
            inside.push(still);
        }
        el.replaceWith(...inside);
    }

    // How tall the message is, and how wide it insists on being.
    let tallest = 0;
    let lastWidth = 0;
    let said = "";
    function measure() {
        if (innerWidth !== lastWidth) {
            lastWidth = innerWidth;
            tallest = 0;
        }
        if (root.scrollHeight > innerHeight) {
            tallest = root.scrollHeight;
        }
        const size = [Math.ceil(Math.max(root.getBoundingClientRect().height, tallest)), Math.max(root.scrollWidth, body ? body.scrollWidth : 0), innerWidth];
        if (said !== size.join()) {
            said = size.join();
            say("size", ...size);
        }
    }

    // Designed mail turned dark the way Outlook's dark mode does it, in
    // OKLab. The same sums as darkmail.h, which the plain engine uses.
    const pivot = 0.6;
    const inkTop = 0.94;
    const toLinear = v => v <= 0.04045 ? v / 12.92 : Math.pow((v + 0.055) / 1.055, 2.4);
    const fromLinear = v => v <= 0.0031308 ? v * 12.92 : 1.055 * Math.pow(v, 1 / 2.4) - 0.055;
    const clamp = (v, lo, hi) => Math.min(hi, Math.max(lo, v));
    const luminance = c => 0.2126 * toLinear(c[0]) + 0.7152 * toLinear(c[1]) + 0.0722 * toLinear(c[2]);
    const contrast = (a, b) => {
        const la = luminance(a);
        const lb = luminance(b);
        return (Math.max(la, lb) + 0.05) / (Math.min(la, lb) + 0.05);
    };
    function toLch(c) {
        const [r, g, b] = c.map(toLinear);
        const l = Math.cbrt(0.4122214708 * r + 0.5363325363 * g + 0.0514459929 * b);
        const m = Math.cbrt(0.2119034982 * r + 0.6806995451 * g + 0.1073969566 * b);
        const s = Math.cbrt(0.0883024619 * r + 0.2817188376 * g + 0.6299787005 * b);
        const A = 1.9779984951 * l - 2.4285922050 * m + 0.4505937099 * s;
        const B = 0.0259040371 * l + 0.7827717662 * m - 0.8086757660 * s;
        return { l: 0.2104542553 * l + 0.7936177850 * m - 0.0040720468 * s, c: Math.hypot(A, B), h: Math.atan2(B, A) };
    }
    function lchToLinear(p) {
        const A = p.c * Math.cos(p.h);
        const B = p.c * Math.sin(p.h);
        const l = Math.pow(p.l + 0.3963377774 * A + 0.2158037573 * B, 3);
        const m = Math.pow(p.l - 0.1055613458 * A - 0.0638541728 * B, 3);
        const s = Math.pow(p.l - 0.0894841775 * A - 1.2914855480 * B, 3);
        return [4.0767416621 * l - 3.3077115913 * m + 0.2309699292 * s, -1.2684380046 * l + 2.6097574011 * m - 0.3413193965 * s,
            -0.0041960863 * l - 0.7034186147 * m + 1.7076147010 * s];
    }
    function fromLch(p, alpha) {
        p = { l: clamp(p.l, 0, 1), c: p.c, h: p.h };
        const shown = rgb => rgb.every(v => v >= -1e-4 && v <= 1 + 1e-4);
        let rgb = lchToLinear(p);
        if (!shown(rgb)) {
            let lo = 0;
            let hi = p.c;
            for (let i = 0; i < 16; i++) {
                const mid = (lo + hi) / 2;
                if (shown(lchToLinear({ l: p.l, c: mid, h: p.h }))) {
                    lo = mid;
                } else {
                    hi = mid;
                }
            }
            rgb = lchToLinear({ l: p.l, c: lo, h: p.h });
        }
        return [...rgb.map(v => clamp(fromLinear(clamp(v, 0, 1)), 0, 1)), alpha];
    }
    let surface = [1, 1, 1, 1];
    function darkBack(c) {
        const p = toLch(c.slice(0, 3));
        const keep = pivot + Math.min(p.c, 0.15) / 0.15 * 0.25;
        if (p.l < keep) {
            return c;
        }
        if (p.l >= 0.975 && p.c < 0.02) {
            return [surface[0], surface[1], surface[2], c[3]];
        }
        const floor = toLch(surface.slice(0, 3)).l;
        const l = floor + (1 - p.l) / (1 - keep) * (keep - floor);
        return fromLch({ l, c: p.c * Math.sqrt(l / p.l), h: p.h }, c[3]);
    }
    function turned(c) {
        const p = toLch(c.slice(0, 3));
        return p.l >= pivot ? c : fromLch({ l: inkTop - p.l / pivot * (inkTop - pivot), c: p.c, h: p.h }, c[3]);
    }
    const darkLine = c => toLch(c.slice(0, 3)).l >= pivot ? darkBack(c) : turned(c);
    function legible(text, behind, ratio) {
        if (text[3] === 0 || contrast(text, behind) >= ratio) {
            return text;
        }
        const p = toLch(text.slice(0, 3));
        let lo = p.l;
        let hi = luminance(text) >= luminance(behind) ? 1 : 0;
        let best = fromLch({ l: hi, c: p.c, h: p.h }, text[3]);
        if (contrast(best, behind) < ratio) {
            return best;
        }
        for (let i = 0; i < 14; i++) {
            const mid = (lo + hi) / 2;
            const c = fromLch({ l: mid, c: p.c, h: p.h }, text[3]);
            if (contrast(c, behind) >= ratio) {
                hi = mid;
                best = c;
            } else {
                lo = mid;
            }
        }
        return best;
    }
    function darkInk(c, behind) {
        const other = turned(c);
        return legible(contrast(other, behind) >= contrast(c, behind) ? other : c, behind, 4.5);
    }
    function parse(text) {
        const m = /^rgba?\(([\d.]+), ([\d.]+), ([\d.]+)(?:, ([\d.]+))?\)$/.exec(text);
        return m ? [m[1] / 255, m[2] / 255, m[3] / 255, m[4] === undefined ? 1 : +m[4]] : null;
    }
    const write = c => `rgba(${c.slice(0, 3).map(v => Math.round(v * 255)).join()},${c[3]})`;
    const over = (c, behind) => c[3] >= 1 ? c : [0, 1, 2].map(i => c[i] * c[3] + behind[i] * (1 - c[3])).concat(1);
    const same = (a, b) => a.every((v, i) => Math.abs(v - b[i]) < 0.002);

    function darken() {
        // Everything is read before anything is changed: a colour already
        // turned over would be handed down and turned back.
        const changes = [];
        const set = (el, name, was, now) => {
            if (!same(was, now)) {
                changes.push([el, name, write(now)]);
            }
        };
        const visit = (el, behind, picture) => {
            if (el instanceof SVGElement) {
                return;
            }
            const style = getComputedStyle(el);
            const back = parse(style.backgroundColor);
            if (back && back[3] > 0) {
                const now = darkBack(back);
                set(el, "background-color", back, now);
                behind = over(now, behind);
                picture = picture && back[3] < 0.9;
            }
            if (style.backgroundImage !== "none") {
                if (style.backgroundImage.includes("url(")) {
                    picture = true;
                } else {
                    let first = null;
                    const now = style.backgroundImage.replace(/rgba?\([^)]*\)/g, text => {
                        const c = parse(text);
                        if (!c) {
                            return text;
                        }
                        const dark = darkBack(c);
                        first = first || dark;
                        return write(dark);
                    });
                    changes.push([el, "background-image", now]);
                    behind = first ? over(first, behind) : behind;
                }
            }
            // Over a picture the sender's colours were chosen for it.
            const ink = parse(style.color);
            if (ink && ink[3] > 0 && !picture) {
                changes.push([el, "color", write(darkInk(ink, behind))]);
            } else if (ink) {
                changes.push([el, "color", write(ink)]);
            }
            for (const side of ["top", "right", "bottom", "left"]) {
                if (style.getPropertyValue(`border-${side}-style`) !== "none" && parseFloat(style.getPropertyValue(`border-${side}-width`)) > 0) {
                    const line = parse(style.getPropertyValue(`border-${side}-color`));
                    if (line && line[3] > 0) {
                        set(el, `border-${side}-color`, line, darkLine(line));
                    }
                }
            }
            for (const child of el.children) {
                visit(child, behind, picture);
            }
        };
        visit(root, surface, false);
        for (const [el, name, value] of changes) {
            el.style.setProperty(name, value, "important");
        }
    }

    // Finding words: small letters, without accents, with straight quotes.
    function plain(c) {
        if (c < "\x80") {
            return c.toLowerCase();
        }
        if (/\p{Cf}/u.test(c)) {
            return "";
        }
        if (c === "\u2018" || c === "\u2019") {
            return "'";
        }
        if (c === "\u201c" || c === "\u201d") {
            return "\"";
        }
        return c.toLowerCase().replace("ß", "ss").normalize("NFD").replace(/[\u0300-\u036f]/g, "");
    }
    let line = null;
    let letters = null;
    function collect() {
        line = "";
        letters = [];
        const space = () => {
            if (line && !line.endsWith(" ")) {
                line += " ";
                letters.push(null);
            }
        };
        const visit = node => {
            if (node.nodeType === Node.TEXT_NODE) {
                for (let i = 0; i < node.data.length; i++) {
                    const c = node.data[i];
                    if (/\s/.test(c)) {
                        space();
                        continue;
                    }
                    for (const p of plain(c)) {
                        line += p;
                        letters.push([node, i]);
                    }
                }
            } else if (node.nodeType === Node.ELEMENT_NODE && !["STYLE", "TITLE", "HEAD", "TEMPLATE"].includes(node.tagName)) {
                const style = getComputedStyle(node);
                if (style.display === "none" || style.visibility !== "visible" || parseFloat(style.fontSize) <= 1) {
                    return;
                }
                const apart = node.tagName === "BR" || !["inline", "contents"].includes(style.display);
                if (apart) {
                    space();
                }
                node.childNodes.forEach(visit);
                if (apart) {
                    space();
                }
            }
        };
        if (body) {
            visit(body);
        }
    }
    let found = [];
    function find(words) {
        const wanted = [...words].map(c => /\s/.test(c) ? " " : plain(c)).join("").replace(/ +/g, " ");
        found = [];
        if (wanted.trim()) {
            if (line === null) {
                collect();
            }
            for (let at = line.indexOf(wanted); at >= 0 && found.length < 5000; at = line.indexOf(wanted, at + wanted.length)) {
                let first = at;
                let last = at + wanted.length - 1;
                while (first < last && !letters[first]) {
                    first++;
                }
                while (last > first && !letters[last]) {
                    last--;
                }
                if (letters[first] && letters[last]) {
                    const range = new Range();
                    range.setStart(...letters[first]);
                    range.setEnd(letters[last][0], letters[last][1] + 1);
                    found.push(range);
                }
            }
        }
        CSS.highlights.set("wildos-found", new Highlight(...found));
        CSS.highlights.delete("wildos-here");
        places();
    }
    function places() {
        say("found", found.map(range => {
            const r = range.getBoundingClientRect();
            return [r.left + scrollX, r.top + scrollY, r.width, r.height];
        }));
    }
    function here(index) {
        if (found[index]) {
            const one = new Highlight(found[index]);
            one.priority = 1;
            CSS.highlights.set("wildos-here", one);
        } else {
            CSS.highlights.delete("wildos-here");
        }
    }

    const colours = document.createElement("style");
    const highlights = CSS.supports("selector(::highlight(a))");
    function paint(c) {
        colours.textContent = `::selection{background:${c.selection}}` + (highlights
            ? `::highlight(wildos-found){background-color:${c.found}}::highlight(wildos-here){background-color:${c.here};color:${c.hereInk}}` : "");
        if (!colours.parentNode) {
            (document.head || root).append(colours);
        }
    }

    // Links. Mail opens them, after looking at where they really lead.
    const linkAt = node => node instanceof Element ? node.closest("a[href],area[href]") : node?.parentElement?.closest("a[href]");
    const wordsOf = link => (link.innerText || link.querySelector("img[alt]")?.alt || link.alt || "").trim();
    let hovered = null;
    function hover(link) {
        if (link !== hovered) {
            hovered = link;
            say("hover", link ? link.getAttribute("href").trim() : "", link ? wordsOf(link) : "");
        }
    }
    addEventListener("mouseover", e => hover(linkAt(e.target) || null), true);
    root.addEventListener("mouseleave", () => hover(null));
    function follow(e) {
        const link = linkAt(e.target);
        if (!link) {
            return;
        }
        e.preventDefault();
        e.stopPropagation();
        const address = link.getAttribute("href").trim();
        if (address.startsWith("#")) {
            let name = address.slice(1);
            try {
                name = decodeURIComponent(name);
            } catch {}
            const place = name && (document.getElementById(name) || document.getElementsByName(name)[0]);
            if (place) {
                say("jump", place.getBoundingClientRect().top + scrollY);
            }
        } else if (address && (e.button === 0 || e.button === 1)) {
            say("link", address, wordsOf(link));
        }
    }
    addEventListener("click", follow, true);
    addEventListener("auxclick", follow, true);
    addEventListener("submit", e => e.preventDefault(), true);
    addEventListener("dragstart", e => e.preventDefault(), true);
    addEventListener("contextmenu", e => {
        e.preventDefault();
        const link = linkAt(e.target);
        say("menu", link ? link.getAttribute("href").trim() : "", link ? wordsOf(link) : "", e.clientX, e.clientY);
    }, true);

    // Chosen text.
    let chosen = false;
    document.addEventListener("selectionchange", () => {
        const now = !getSelection().isCollapsed;
        if (now || chosen) {
            chosen = now;
            say("chosen", now ? getSelection().toString() : "");
        }
    });
    let held = null;
    addEventListener("mousedown", e => {
        if (e.button === 0) {
            held = { x: e.clientX, y: e.clientY };
        }
    }, true);
    addEventListener("mousemove", e => {
        if (held && e.buttons & 1) {
            held = { x: e.clientX, y: e.clientY };
            say("drag", e.clientY);
        }
    }, true);
    addEventListener("mouseup", () => {
        if (held) {
            held = null;
            say("drop");
        }
    }, true);
    // The pane scrolled under a still mouse: the selection follows it.
    function extend(by) {
        if (!held) {
            return;
        }
        held.y += by;
        const at = caretAt(held.x, held.y);
        if (at && getSelection().anchorNode) {
            getSelection().extend(at.startContainer, at.startOffset);
        }
    }
    const caretAt = (x, y) => document.caretRangeFromPoint(clamp(x, 0, innerWidth - 1), clamp(y, 0, innerHeight - 1));

    // Only Mail moves the page, which the pane scrolls as part of itself.
    let top = 0;
    function moveTo(y) {
        top = y;
        scrollTo({ left: 0, top: y, behavior: "instant" });
        return new Promise(done => requestAnimationFrame(() => requestAnimationFrame(() => done(y))));
    }
    addEventListener("scroll", () => {
        if (Math.abs(scrollY - top) > 1 || scrollX !== 0) {
            scrollTo({ left: 0, top, behavior: "instant" });
        }
    });

    // A picture that isn't shown leaves its words, or its room, not the mark
    // of something broken, which an img with no address doesn't get.
    function missing(img) {
        if (img.alt.trim()) {
            img.removeAttribute("srcset");
            img.removeAttribute("src");
        } else {
            img.style.visibility = "hidden";
        }
    }
    addEventListener("error", e => {
        if (e.target instanceof HTMLImageElement && e.target.hasAttribute("src")) {
            missing(e.target);
        }
    }, true);
    for (const img of document.images) {
        if (img.complete && !img.naturalWidth) {
            missing(img);
        }
    }

    globalThis.wildos = {
        start(options) {
            paint(options.colours);
            if (options.surface) {
                surface = parse(options.surface) || surface;
                darken();
            }
            measure();
            new ResizeObserver(measure).observe(root);
            addEventListener("resize", measure);
            addEventListener("load", measure);
            requestAnimationFrame(() => requestAnimationFrame(() => say("ready")));
        },
        paint,
        find,
        places,
        here,
        extend,
        // Choosing that starts in the margin beside the message.
        from(x, y) {
            held = { x, y };
            const at = caretAt(x, y);
            if (at) {
                getSelection().collapse(at.startContainer, at.startOffset);
            }
        },
        to(x, y) {
            if (held) {
                held = { x, y };
                extend(0);
                say("drag", y);
            }
        },
        drop() {
            held = null;
            say("drop");
        },
        moveTo(y) {
            moveTo(y).then(() => say("moved", y));
        },
        plate(address) {
            for (const img of document.images) {
                if (img.src === address) {
                    img.style.setProperty("background-color", "#f3f3f3", "important");
                    img.style.setProperty("border-radius", "4px");
                }
            }
        },
        // For the tests: the words at a place in what is drawn.
        at(x, y) {
            say("at", document.elementFromPoint(x, y)?.textContent.trim().slice(0, 40) ?? "");
        },
        selectAll() {
            getSelection().selectAllChildren(body || root);
        },
        clear() {
            getSelection().removeAllRanges();
        },
    };
    say("here");
})();

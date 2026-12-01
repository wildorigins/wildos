pragma ComponentBehavior: Bound

import QtQuick

// A QR code for the recovery key, made here so the key never leaves this
// process. Alphanumeric mode (capitals, digits and the dash), error
// correction M, versions 1 to 3 (up to 61 characters), which covers the
// 35 characters of a recovery key. Dark modules on white with the four
// module quiet zone scanners expect, in either colour scheme.
//
// The encoder follows ISO/IEC 18004 as Project Nayuki's reference
// implementation lays it out.
Item {
    id: qr

    property string text
    // Rows of "1" (dark) and "0", for printing.
    readonly property var rows: encode(text.toUpperCase())

    implicitWidth: 200
    implicitHeight: 200

    Canvas {
        id: canvas
        anchors.fill: parent
        onWidthChanged: requestPaint()
        onHeightChanged: requestPaint()
        onPaint: {
            const ctx = getContext("2d");
            ctx.reset();
            ctx.fillStyle = "#ffffff";
            ctx.fillRect(0, 0, width, height);
            const n = qr.rows.length;
            if (n === 0) {
                return;
            }
            const cell = Math.floor(Math.min(width, height) / (n + 8));
            const off = Math.floor((Math.min(width, height) - cell * n) / 2);
            ctx.fillStyle = "#000000";
            for (let y = 0; y < n; y++) {
                for (let x = 0; x < n; x++) {
                    if (qr.rows[y][x] === "1") {
                        ctx.fillRect(off + x * cell, off + y * cell, cell, cell);
                    }
                }
            }
        }
    }

    onRowsChanged: canvas.requestPaint()

    readonly property string alphabet: "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ $%*+-./:"
    // Version: [data codewords, error correction codewords], level M, one block.
    readonly property var versions: [null, [16, 10], [28, 16], [44, 26]]

    function encode(value) {
        if (value.length === 0) {
            return [];
        }
        for (let i = 0; i < value.length; i++) {
            if (alphabet.indexOf(value[i]) < 0) {
                return [];
            }
        }
        const bits = [];
        const put = (v, len) => {
            for (let i = len - 1; i >= 0; i--) {
                bits.push((v >>> i) & 1);
            }
        };
        put(0x2, 4);
        put(value.length, 9);
        for (let i = 0; i + 1 < value.length; i += 2) {
            put(alphabet.indexOf(value[i]) * 45 + alphabet.indexOf(value[i + 1]), 11);
        }
        if (value.length % 2 === 1) {
            put(alphabet.indexOf(value[value.length - 1]), 6);
        }
        let version = 0;
        for (let v = 1; v < versions.length; v++) {
            if (bits.length <= versions[v][0] * 8) {
                version = v;
                break;
            }
        }
        if (version === 0) {
            return [];
        }
        const capacity = versions[version][0] * 8;
        put(0, Math.min(4, capacity - bits.length));
        put(0, (8 - bits.length % 8) % 8);
        for (let pad = 0xEC; bits.length < capacity; pad ^= 0xEC ^ 0x11) {
            put(pad, 8);
        }
        const data = [];
        for (let i = 0; i < bits.length; i += 8) {
            let b = 0;
            for (let j = 0; j < 8; j++) {
                b = (b << 1) | bits[i + j];
            }
            data.push(b);
        }
        const codewords = data.concat(remainder(data, divisor(versions[version][1])));
        return draw(version, codewords);
    }

    function multiply(x, y) {
        let z = 0;
        for (let i = 7; i >= 0; i--) {
            z = (z << 1) ^ ((z >>> 7) * 0x11D);
            z ^= ((y >>> i) & 1) * x;
        }
        return z;
    }

    function divisor(degree) {
        const result = [];
        for (let i = 0; i < degree - 1; i++) {
            result.push(0);
        }
        result.push(1);
        let root = 1;
        for (let i = 0; i < degree; i++) {
            for (let j = 0; j < result.length; j++) {
                result[j] = multiply(result[j], root);
                if (j + 1 < result.length) {
                    result[j] ^= result[j + 1];
                }
            }
            root = multiply(root, 0x02);
        }
        return result;
    }

    function remainder(data, div) {
        const result = div.map(() => 0);
        for (const b of data) {
            const factor = b ^ result.shift();
            result.push(0);
            for (let i = 0; i < div.length; i++) {
                result[i] ^= multiply(div[i], factor);
            }
        }
        return result;
    }

    function draw(version, codewords) {
        const size = version * 4 + 17;
        const modules = [];
        const fixed = [];
        for (let y = 0; y < size; y++) {
            modules.push(new Array(size).fill(false));
            fixed.push(new Array(size).fill(false));
        }
        const set = (x, y, dark) => {
            modules[y][x] = dark;
            fixed[y][x] = true;
        };
        for (let i = 0; i < size; i++) {
            set(6, i, i % 2 === 0);
            set(i, 6, i % 2 === 0);
        }
        const finder = (cx, cy) => {
            for (let dy = -4; dy <= 4; dy++) {
                for (let dx = -4; dx <= 4; dx++) {
                    const x = cx + dx, y = cy + dy;
                    if (x >= 0 && x < size && y >= 0 && y < size) {
                        const d = Math.max(Math.abs(dx), Math.abs(dy));
                        set(x, y, d !== 2 && d !== 4);
                    }
                }
            }
        };
        finder(3, 3);
        finder(size - 4, 3);
        finder(3, size - 4);
        if (version > 1) {
            const c = size - 7;
            for (let dy = -2; dy <= 2; dy++) {
                for (let dx = -2; dx <= 2; dx++) {
                    set(c + dx, c + dy, Math.max(Math.abs(dx), Math.abs(dy)) !== 1);
                }
            }
        }
        format(set, size, 0);

        let i = 0;
        for (let right = size - 1; right >= 1; right -= 2) {
            if (right === 6) {
                right = 5;
            }
            for (let vert = 0; vert < size; vert++) {
                for (let j = 0; j < 2; j++) {
                    const x = right - j;
                    const upward = ((right + 1) & 2) === 0;
                    const y = upward ? size - 1 - vert : vert;
                    if (!fixed[y][x] && i < codewords.length * 8) {
                        modules[y][x] = ((codewords[i >>> 3] >>> (7 - (i & 7))) & 1) === 1;
                        i++;
                    }
                }
            }
        }

        let best = null;
        let bestScore = Infinity;
        for (let mask = 0; mask < 8; mask++) {
            const trial = modules.map(r => r.slice());
            for (let y = 0; y < size; y++) {
                for (let x = 0; x < size; x++) {
                    if (!fixed[y][x] && masked(mask, x, y)) {
                        trial[y][x] = !trial[y][x];
                    }
                }
            }
            format((x, y, dark) => { trial[y][x] = dark; }, size, mask);
            const score = penalty(trial, size);
            if (score < bestScore) {
                bestScore = score;
                best = trial;
            }
        }
        return best.map(r => r.map(d => d ? "1" : "0").join(""));
    }

    function masked(mask, x, y) {
        switch (mask) {
        case 0: return (x + y) % 2 === 0;
        case 1: return y % 2 === 0;
        case 2: return x % 3 === 0;
        case 3: return (x + y) % 3 === 0;
        case 4: return (Math.floor(x / 3) + Math.floor(y / 2)) % 2 === 0;
        case 5: return x * y % 2 + x * y % 3 === 0;
        case 6: return (x * y % 2 + x * y % 3) % 2 === 0;
        default: return ((x + y) % 2 + x * y % 3) % 2 === 0;
        }
    }

    // Level M's format bits are 00, so the five data bits are the mask.
    function format(set, size, mask) {
        const data = mask;
        let rem = data;
        for (let i = 0; i < 10; i++) {
            rem = (rem << 1) ^ ((rem >>> 9) * 0x537);
        }
        const bits = ((data << 10) | rem) ^ 0x5412;
        const bit = i => ((bits >>> i) & 1) === 1;
        for (let i = 0; i <= 5; i++) {
            set(8, i, bit(i));
        }
        set(8, 7, bit(6));
        set(8, 8, bit(7));
        set(7, 8, bit(8));
        for (let i = 9; i < 15; i++) {
            set(14 - i, 8, bit(i));
        }
        for (let i = 0; i < 8; i++) {
            set(size - 1 - i, 8, bit(i));
        }
        for (let i = 8; i < 15; i++) {
            set(8, size - 15 + i, bit(i));
        }
        set(8, size - 8, true);
    }

    function penalty(m, size) {
        let score = 0;
        const line = get => {
            let run = 1;
            let s = 0;
            let text = get(0) ? "1" : "0";
            for (let i = 1; i < size; i++) {
                const d = get(i);
                text += d ? "1" : "0";
                if (d === get(i - 1)) {
                    run++;
                } else {
                    if (run >= 5) s += run - 2;
                    run = 1;
                }
            }
            if (run >= 5) s += run - 2;
            const padded = "0000" + text + "0000";
            for (let at = padded.indexOf("1011101"); at >= 0; at = padded.indexOf("1011101", at + 1)) {
                if (padded.substr(at - 4, 4) === "0000" || padded.substr(at + 7, 4) === "0000") {
                    s += 40;
                }
            }
            return s;
        };
        let dark = 0;
        for (let y = 0; y < size; y++) {
            score += line(x => m[y][x]);
            score += line(x => m[x][y]);
            for (let x = 0; x < size; x++) {
                if (m[y][x]) dark++;
                if (x + 1 < size && y + 1 < size && m[y][x] === m[y][x + 1] && m[y][x] === m[y + 1][x] && m[y][x] === m[y + 1][x + 1]) {
                    score += 3;
                }
            }
        }
        score += Math.floor(Math.abs(dark * 20 - size * size * 10) / (size * size)) * 10;
        return score;
    }
}

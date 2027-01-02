// The search over the pages of Settings, which Start uses too. Run with:
// QT_QPA_PLATFORM=offscreen qmltestrunner -input tests/tst_pagesearch.qml
import QtQuick
import QtTest
import "../qml/components/Pages.js" as PageList

TestCase {
    name: "pagesearch"

    function ids(text) {
        const found = PageList.match(text, id => id !== "windowsapp");
        return found.partial ? [] : found.pages.map(p => p.id);
    }

    function test_everyPageByItsName() {
        for (const id in PageList.all) {
            if (id !== "windowsapp") {
                compare(ids(PageList.all[id].title)[0], id);
            }
        }
    }

    function test_words_data() {
        return [
            { tag: "widgets", page: "edgewidgets" },
            { tag: "top bar", page: "topbar" },
            { tag: "screensaver", page: "screensaver" },
            { tag: "screen saver", page: "screensaver" },
            { tag: "hot corners", page: "multitasking" },
            { tag: "how do i change the wallpaper", page: "background" },
            { tag: "colors", page: "colours" },
            { tag: "transparency", page: "personalisation" },
            { tag: "bluetoth", page: "bluetooth" },
        ];
    }
    function test_words(data) {
        compare(ids(data.tag)[0], data.page);
    }

    // Settings by their own names, which no keyword list has in full (#875).
    function test_options() {
        PageList.useOptions({
            taskbar: { context: "TaskbarPage", names: ["Show the input indicator", "Show seconds in the clock"] },
            datetime: { context: "DateTimePage", names: ["Show seconds in the clock"] },
            fonts: { context: "FontsPage", names: ["Add fonts"] },
            home: { context: "HomePage", names: ["Sleep"] }
        });
        compare(ids("show the input indicator"), ["taskbar"]);
        compare(ids("show the input "), ["taskbar"]);
        verify(PageList.match("show the input indicator", () => true).pages[0].exact);
        verify(!PageList.match("show the input", () => true).pages[0].exact);
        verify(ids("show seconds in the clock").slice(0, 2).includes("datetime"));
        compare(ids("add font")[0], "fonts");
        compare(ids("sleep")[0], "power");
        compare(ids("keyboard")[0], "keyboard");
        compare(ids("invoice march"), []);
        PageList.useOptions({});
        verify(!ids("show the input indicator").includes("taskbar"));
    }

    function test_everyAlphabet() {
        compare(PageList.fold("Écran, Wi-Fi"), "ecran wi fi");
        compare(PageList.fold("Панель задач"), "панель задач");
        compare(PageList.fold("الشاشة"), "الشاشة");
        compare(PageList.matchLevel(["壁纸"], ["桌面壁纸"], 3), 1);
        compare(PageList.matchLevel(["зад"], ["панель", "задач"], 3), 1);
    }

    function test_partial() {
        verify(PageList.match("invoice display", () => true).partial);
        compare(PageList.match("zzzz", () => true).pages.length, 0);
    }
}

import QtQuick
import QtTest
import WildOS.Videos

Item {
    id: root
    width: 900
    height: 700

    Component {
        id: barComponent
        TrimBar {
            width: 800
            duration: 20
            start: 0
            end: 20
            onStartMoved: seconds => start = seconds
            onEndMoved: seconds => end = seconds
        }
    }
    Component {
        id: frameComponent
        CropFrame {
            width: 640
            height: 360
        }
    }

    TestCase {
        name: "TrimBar"
        when: windowShown

        function test_handlesNeverCross() {
            const bar = createTemporaryObject(barComponent, root);
            bar.moveStart(12);
            compare(bar.start, 12);
            bar.moveEnd(3);
            compare(bar.end, 12.5);
            bar.moveStart(19);
            compare(bar.start, 12);
            bar.moveEnd(99);
            compare(bar.end, 20);
            bar.moveStart(-4);
            compare(bar.start, 0);
        }
        function test_drag() {
            const bar = createTemporaryObject(barComponent, root);
            const y = bar.height / 2;
            mousePress(bar, 7, y);
            mouseMove(bar, 7 + 193, y);
            mouseMove(bar, 7 + 386, y);
            mouseRelease(bar, 7 + 386, y);
            verify(Math.abs(bar.start - 10) < 0.05, bar.start);
            compare(bar.end, 20);
        }
        function test_shortVideo() {
            const bar = createTemporaryObject(barComponent, root, { duration: 0.3, end: 0.3 });
            bar.moveStart(0.2);
            compare(bar.start, 0);
        }
        function test_keys() {
            const bar = createTemporaryObject(barComponent, root);
            bar.moveStart(5);
            bar.children[4].forceActiveFocus();
            keyClick(Qt.Key_Right);
            fuzzyCompare(bar.start, 5.1, 0.001);
            keyClick(Qt.Key_Left, Qt.ShiftModifier);
            fuzzyCompare(bar.start, 4.1, 0.001);
            keyClick(Qt.Key_Home);
            compare(bar.start, 0);
        }
    }

    TestCase {
        name: "CropFrame"
        when: windowShown

        function inside(frame) {
            const a = frame.area;
            verify(a.x >= -1e-6 && a.y >= -1e-6 && a.x + a.width <= 1 + 1e-6 && a.y + a.height <= 1 + 1e-6, JSON.stringify(a));
            verify(a.width >= 0.02 && a.height >= 0.02, JSON.stringify(a));
        }
        // The shape of the frame as the eye sees it.
        function shape(frame) {
            return frame.area.width / frame.area.height * frame.pictureRatio;
        }

        function test_fit_data() {
            return [{ picture: 16 / 9, ratio: 1 }, { picture: 16 / 9, ratio: 9 / 16 }, { picture: 9 / 16, ratio: 16 / 9 }, { picture: 9 / 16, ratio: 9 / 16 },
                { picture: 2.39, ratio: 16 / 9 }];
        }
        function test_fit(data) {
            const frame = createTemporaryObject(frameComponent, root, { pictureRatio: data.picture, ratio: data.ratio, area: Qt.rect(0.6, 0.6, 0.3, 0.3) });
            frame.fit();
            inside(frame);
            fuzzyCompare(shape(frame), data.ratio, 0.001);
            fuzzyCompare(Math.max(frame.area.width, frame.area.height), 1, 0.001);
        }
        function test_everySideStaysInside() {
            for (const ratio of [0, 1, 16 / 9, 9 / 16]) {
                for (const h of [-1, 0, 1]) {
                    for (const v of [-1, 0, 1]) {
                        for (const d of [[-2, -2], [2, 2], [0.1, -0.1], [-0.07, 0.2], [2, -2]]) {
                            if (h === 0 && v === 0) {
                                continue;
                            }
                            const frame = createTemporaryObject(frameComponent, root, { ratio: ratio, area: Qt.rect(0.3, 0.3, 0.3, 0.3) });
                            frame.fit();
                            frame.resize(frame.area, -1, -1, 0.4, 0.4);
                            const from = frame.area;
                            frame.resize(from, h, v, d[0], d[1]);
                            inside(frame);
                            if (ratio > 0) {
                                fuzzyCompare(shape(frame), ratio, 0.001);
                            }
                            // The corner across from the one pulled stays put.
                            if (h > 0) fuzzyCompare(frame.area.x, from.x, 0.001);
                            if (h < 0) fuzzyCompare(frame.area.x + frame.area.width, from.x + from.width, 0.001);
                            if (v > 0) fuzzyCompare(frame.area.y, from.y, 0.001);
                            if (v < 0) fuzzyCompare(frame.area.y + frame.area.height, from.y + from.height, 0.001);
                        }
                    }
                }
            }
        }
        function test_move() {
            const frame = createTemporaryObject(frameComponent, root, { area: Qt.rect(0.2, 0.2, 0.5, 0.5) });
            mousePress(frame, 300, 160);
            mouseMove(frame, 200, 160);
            mouseMove(frame, 0, 160);
            mouseRelease(frame, 0, 160);
            compare(frame.area.x, 0);
            fuzzyCompare(frame.area.y, 0.2, 0.001);
            fuzzyCompare(frame.area.width, 0.5, 0.001);
        }
    }
}

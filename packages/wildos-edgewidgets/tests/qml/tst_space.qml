import QtQuick
import QtTest
import org.wildos.edgewidgets

// The room the edges keep from windows, and from each other.
Item {
    id: root
    width: 1280
    height: 900

    Component {
        id: ownerComponent
        ScreenWidgets {
        }
    }

    TestCase {
        name: "Space"
        when: windowShown

        function init() {
            EdgeApp.editing = false;
        }
        function cleanup() {
            EdgeConfig.reserve = false;
        }

        function open(layout) {
            EdgeConfig.saved = layout;
            const owner = createTemporaryObject(ownerComponent, root, { screen: root.Screen });
            owner.use(EdgeConfig.layout(""));
            return owner;
        }

        // The surface is the window's own object, not one of its items.
        function surface(window) {
            for (let i = 0; i < window.data.length; ++i) {
                if (window.data[i] && window.data[i].exclusiveZone !== undefined) {
                    return window.data[i];
                }
            }
            return null;
        }

        function test_onlyHiddenWidgets() {
            EdgeConfig.reserve = true;
            const owner = open({ top: ["w0"], right: ["hidden"] });
            tryCompare(surface(owner.topStack.object), "exclusiveZone", EdgeMetrics.thickness("top"));
            compare(surface(owner.rightStack.object).exclusiveZone, 0);
        }

        function test_oneShows() {
            EdgeConfig.reserve = true;
            const owner = open({ right: ["hidden", "w0"] });
            tryCompare(surface(owner.rightStack.object), "exclusiveZone", EdgeMetrics.thickness("right"));
        }

        function test_sideBesideAnEmptyTop() {
            const owner = open({ top: ["hidden"], right: ["w0"] });
            compare(surface(owner.rightStack.object).marginStart, 0);
        }

        function test_sideBesideATop() {
            const owner = open({ top: ["w0"], right: ["w1"] });
            tryCompare(surface(owner.rightStack.object), "marginStart", EdgeMetrics.stripHeight);
        }
    }
}

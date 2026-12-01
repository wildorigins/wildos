import QtQuick
import org.wildos.edgewidgets

// Everything on one display: its saved layout, a surface for each edge and,
// in edit mode, the overlay. Layouts are saved by the output's name; a
// display seen for the first time starts with no widgets.
QtObject {
    id: screenWidgets

    required property var screen

    readonly property string display: screen ? screen.name : ""
    property var layout: EdgeMetrics.emptyLayout()
    // Each edge's list on its own, replaced only when that edge changes:
    // a stack rebuilds its widgets whenever its list is replaced.
    property var topIds: []
    property var bottomIds: []
    property var leftIds: []
    property var rightIds: []

    function ids(edge) {
        return edge === "top" ? topIds : edge === "bottom" ? bottomIds : edge === "left" ? leftIds : rightIds;
    }

    function use(next) {
        layout = next;
        const same = (a, b) => JSON.stringify(a) === JSON.stringify(b);
        if (!same(next.top, topIds)) {
            topIds = next.top;
        }
        if (!same(next.bottom, bottomIds)) {
            bottomIds = next.bottom;
        }
        if (!same(next.left, leftIds)) {
            leftIds = next.left;
        }
        if (!same(next.right, rightIds)) {
            rightIds = next.right;
        }
    }
    // The edge the last drop went to; clicking a widget in the tray adds it
    // there.
    property string lastEdge: "right"

    function reload() {
        if (display.length === 0) {
            return;
        }
        use(EdgeConfig.layout(display));
    }

    function stackShown(edge) {
        const stack = edge === "top" ? topStack : edge === "bottom" ? bottomStack : edge === "left" ? leftStack : rightStack;
        return stack.shown;
    }

    // A change waiting to be applied (below).
    property var pending: null

    function copyLayout() {
        const from = pending || layout;
        const copy = EdgeMetrics.emptyLayout();
        for (const edge of EdgeMetrics.edges) {
            copy[edge] = (from[edge] || []).slice();
        }
        return copy;
    }

    // Applied once the click or drop that asked for it has been handled:
    // the stacks rebuild their widgets, which would otherwise destroy the
    // button or handle still running its handler.
    function save(next) {
        pending = next;
        Qt.callLater(commit);
    }

    function commit() {
        if (!pending) {
            return;
        }
        const next = pending;
        pending = null;
        use(next);
        EdgeConfig.setLayout(display, next);
    }

    function removeWidget(edge, id) {
        const next = copyLayout();
        next[edge] = next[edge].filter(x => x !== id);
        save(next);
    }

    // Moves `id` (from `fromEdge`, or from the tray when that is empty) to
    // `index` among the widgets of `toEdge`, counted without it.
    function place(id, fromEdge, toEdge, index) {
        const next = copyLayout();
        for (const edge of EdgeMetrics.edges) {
            next[edge] = next[edge].filter(x => x !== id);
        }
        const list = next[toEdge];
        list.splice(Math.max(0, Math.min(index, list.length)), 0, id);
        lastEdge = toEdge;
        save(next);
    }

    function add(id) {
        place(id, "", lastEdge, copyLayout()[lastEdge].length);
    }

    function placed() {
        let all = [];
        for (const edge of EdgeMetrics.edges) {
            all = all.concat(layout[edge] || []);
        }
        return all;
    }

    Component.onCompleted: reload()

    property Connections watch: Connections {
        target: EdgeConfig
        function onLayoutChanged(display) {
            if (display === screenWidgets.display) {
                screenWidgets.reload();
            }
        }
    }

    property StackWindow topStack: StackWindow { owner: screenWidgets; edge: "top" }
    property StackWindow bottomStack: StackWindow { owner: screenWidgets; edge: "bottom" }
    property StackWindow leftStack: StackWindow { owner: screenWidgets; edge: "left" }
    property StackWindow rightStack: StackWindow { owner: screenWidgets; edge: "right" }

    property Instantiator editor: Instantiator {
        active: EdgeApp.editing && EdgeConfig.enabled
        model: 1
        delegate: EditOverlay {
            owner: screenWidgets
        }
    }
}

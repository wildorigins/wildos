import QtQml
import WildOS.UI as UI
import WildOS.Cooler.Faces

// "Use my theme colours" for the cooler's own screen: the same accent the
// Cooler window reads (WildOS.UI follows Settings) through the same rule
// (Faces.themeColours), kept on the face as either changes.
QtObject {
    id: theme

    property QtObject view
    property bool use: true
    // The Theme blend of the bold faces' ring: the accent at both ends.
    property bool ring: false

    property Binding colours: Binding {
        target: theme.view
        property: "themeColours"
        value: theme.use ? Faces.themeColours(UI.Style.accent, UI.Style.glacier) : null
    }

    property Binding ringFrom: Binding {
        when: theme.ring
        target: theme.view
        property: "ringFrom"
        value: UI.Style.accent
    }

    property Binding ringTo: Binding {
        when: theme.ring
        target: theme.view
        property: "ringTo"
        value: UI.Style.accent
    }
}

pragma ComponentBehavior: Bound

import QtQuick
import WildOS.UI as UI
import org.wildos.edgewidgets

// Windows mode in Settings' words (Windows apps > Windows mode): whether it
// is set up, then running, paused, saved to disk or off, and which Windows
// apps are open (model .w-win). Not offered at all where Windows mode isn't
// installed. A click opens its Settings page.
EdgeWidget {
    id: widget

    title: qsTr("Windows mode")
    iconName: "windowsapps"
    available: winmode.installed
    stripWidth: 200
    implicitHeight: topPadding + bottomPadding + column.implicitHeight

    WindowsModeState {
        id: winmode
    }

    readonly property var info: winmode.status
    // Not "state": Item has one.
    readonly property string phase: winmode.state
    readonly property string vm: winmode.vm
    readonly property var apps: winmode.openApps

    readonly property string big: phase === "setup" ? qsTr("Setting up")
        : phase === "failed" ? qsTr("Needs a look")
        : phase !== "ready" ? qsTr("Not set up")
        : vm === "running" ? qsTr("Running")
        : vm === "paused" ? qsTr("Paused")
        : vm === "saved" ? qsTr("Saved") : qsTr("Off")

    readonly property string detail: {
        if (phase === "setup") {
            return qsTr("%1% done").arg(info.percent || 0);
        }
        if (phase === "failed") {
            return qsTr("Setup didn't finish");
        }
        if (phase !== "ready") {
            return qsTr("Set it up in Settings");
        }
        if (vm === "running") {
            return apps.length === 0 ? qsTr("No apps open")
                : apps.length === 1 ? qsTr("1 app open") : qsTr("%1 apps open").arg(apps.length);
        }
        return vm === "paused" ? qsTr("Opens in about 1 second")
            : vm === "saved" ? qsTr("Opens in about 5 seconds") : qsTr("Opens in about 30 seconds");
    }

    // Which apps, by name, while it runs; the memory Windows holds when
    // Settings has the figure.
    readonly property string third: {
        if (phase === "ready" && vm === "running" && apps.length > 0) {
            return apps.join(", ");
        }
        const held = winmode.size(Number(info.memoryHeld) || 0);
        return phase === "ready" && held.length > 0 ? qsTr("Using %1 of memory").arg(held) : "";
    }

    MouseArea {
        x: -widget.leftPadding
        y: -widget.topPadding
        width: widget.width
        height: widget.height
        enabled: !widget.editing
        cursorShape: Qt.PointingHandCursor
        onClicked: AppsLauncher.openSettings("windowsmode")
    }

    Column {
        id: column
        width: parent.width
        spacing: widget.spacing

        EdgeHeading {
            width: parent.width
            text: widget.title
            iconName: widget.iconName
        }

        Row {
            width: parent.width
            spacing: 10

            UI.Label {
                id: bigLabel
                size: widget.strip ? 23 : 27
                font.weight: UI.Style.weightLight
                lineHeight: 1.08
                width: Math.min(implicitWidth, parent.width * 0.6)
                text: widget.big
            }
            UI.Label {
                anchors.baseline: bigLabel.baseline
                width: parent.width - bigLabel.width - parent.spacing
                size: 12
                color: UI.Style.inkMuted
                text: widget.detail
            }
        }

        UI.Label {
            width: parent.width
            visible: text.length > 0
            size: 12
            color: UI.Style.inkMuted
            text: widget.third
        }
    }
}

/* The installer's help, shipped with it so it works offline: the live
 * system may have no internet. One panel that slides over the right of the
 * sheet, opened on a topic by "Get help", "Help choosing" and each "Show me
 * how" (Installer.openHelp). The view it is in covers the whole sheet, so
 * the rest is dimmed and nothing behind can be pressed; Esc, Close and a
 * press outside the panel close it.
 *
 * After a failed install it also shows the log, which is what a person
 * needs to send with a report.
 */
import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import WildOS.Installer
import WildOS.UI as UI

FocusScope {
    id: help

    readonly property var pages: ({
        "general": {
            title: qsTr("Help with installing"),
            intro: qsTr("Installing takes about 10 minutes. Nothing on your disk changes until you press Install on the last step, so you can look around first."),
            sections: [
                { t: qsTr("Language and keyboard"), b: qsTr("Pick the layout printed on your keys and try it in the box. It matters for the disk password, which you type before anything else loads.") },
                { t: qsTr("This PC"), b: qsTr("Checks this computer. An amber mark is a setting to change in Windows before Wild OS can sit beside it. Replacing Windows needs none of them.") },
                { t: qsTr("Your setup"), b: qsTr("A few questions about how you will use this PC. Anything you skip can be set up later in Settings.") },
                { t: qsTr("Where to install"), b: qsTr("Keep Windows and share the disk, replace it, or set up partitions yourself.") },
                { t: qsTr("Disk password"), b: qsTr("Locks everything when the computer is off. The recovery key is a spare way in, in case you forget it.") },
                { t: qsTr("Afterwards"), b: qsTr("When the computer restarts, Wild OS asks for your region, Wi-Fi and account, and can bring your files across from Windows.") }
            ],
            steps: []
        },
        "choosing": {
            title: qsTr("Which one is right for me?"),
            intro: "",
            sections: [
                { t: qsTr("Keep Windows and add Wild OS"), b: qsTr("Best if you still need Windows now and then. Both stay on the disk, and each time you switch on you pick which one starts. Windows keeps its files, and the space you give Wild OS comes from Windows' free space.") },
                { t: qsTr("Replace Windows with Wild OS"), b: qsTr("Best if you are done with Windows. Everything on the disk is erased, so copy your files to a USB drive or online storage first. Wild OS gets the whole disk.") },
                { t: qsTr("Replace a partition"), b: qsTr("Best if you already made a partition for Wild OS, or want it in place of another system. You pick one partition and only that one is erased. Everything Wild OS needs goes inside it.") },
                { t: qsTr("Set up disks yourself"), b: qsTr("For people who know partitions: decide what each part of the disk is for, its size and whether it is encrypted.") }
            ],
            steps: []
        },
        "virtualisation": {
            title: qsTr("Turning on virtualisation"),
            intro: qsTr("Windows programs run in a copy of Windows that needs the processor's virtualisation. It is a setting in the PC's firmware, the menu it shows before anything starts. Turning it on changes nothing else."),
            sections: [
                { t: qsTr("What it is called"), b: qsTr("Intel VT-x, Intel Virtualization Technology, AMD-V or SVM Mode. It is usually under Advanced, CPU Configuration or Security.") }
            ],
            steps: [
                qsTr("Restart the computer. As it starts, press the key it shows for Setup or BIOS: often F2, Delete, F10 or Esc."),
                qsTr("Find the virtualisation setting and set it to Enabled."),
                qsTr("Save and exit, usually with F10, and start this installer again.")
            ]
        },
        "uefi": {
            title: qsTr("Starting the installer in UEFI mode"),
            intro: qsTr("This installer was started the old way, legacy BIOS mode. Wild OS installs fine like that, but games with anti-cheat need a PC started the modern way, UEFI, with Secure Boot."),
            sections: [],
            steps: [
                qsTr("Restart the computer with the USB stick in. As it starts, press the key for the boot menu: often F12, F11, F8 or Esc."),
                qsTr("Pick the USB stick's entry that starts with UEFI."),
                qsTr("If there is no UEFI entry, open the firmware settings (often F2 or Delete), turn off CSM or Legacy support, save and try again.")
            ]
        },
        "bitlocker": {
            title: qsTr("Pausing BitLocker in Windows"),
            intro: qsTr("BitLocker is Windows' own drive encryption. While it is on, nothing outside Windows can safely make the Windows drive smaller, which is how Wild OS makes room. Suspending it lasts until Windows next restarts, then Windows turns it back on by itself."),
            sections: [
                { t: qsTr("Before you start"), b: qsTr("Make sure you know your Microsoft account password or have your BitLocker recovery key. Windows may ask for it.") }
            ],
            steps: [
                qsTr("Restart the computer and start Windows."),
                qsTr("Open Settings, then Privacy and security, then Device encryption. On some editions, search the Start menu for \"Manage BitLocker\" instead."),
                qsTr("Choose Suspend protection (or Turn off device encryption) and confirm."),
                qsTr("Restart from Windows straight back into this installer, then press Check again.")
            ]
        },
        "faststartup": {
            title: qsTr("Turning off Fast Startup in Windows"),
            intro: qsTr("Fast Startup is a Windows setting. When you shut down, Windows does not really close: it saves itself to the disk and leaves the Windows drive in use. Changing that drive from another system can then lose or damage files. With Fast Startup off, Windows starts a few seconds slower and shuts down properly."),
            sections: [],
            steps: [
                qsTr("Start Windows and open Control Panel, then Hardware and Sound, then Power Options."),
                qsTr("Choose \"Choose what the power buttons do\" on the left."),
                qsTr("Choose \"Change settings that are currently unavailable\"."),
                qsTr("Untick \"Turn on fast startup\" and press Save changes."),
                qsTr("Shut down Windows, start this installer again and press Check again.")
            ]
        },
        "dirty": {
            title: qsTr("Shutting Windows down fully"),
            intro: qsTr("Windows did not finish shutting down last time, so its drive is marked as still in use. Shutting it down properly clears that."),
            sections: [],
            steps: [
                qsTr("Start Windows and sign in."),
                qsTr("Hold the Shift key while you choose Shut down in the Start menu."),
                qsTr("Start this installer again and press Check again.")
            ]
        },
        "space": {
            title: qsTr("Making room in Windows"),
            intro: qsTr("Wild OS needs 40 GB, taken from the free space on the Windows drive. Windows keeps what it already uses."),
            sections: [],
            steps: [
                qsTr("Start Windows and open Settings, then System, then Storage."),
                qsTr("Use Cleanup recommendations, empty the Recycle Bin, and move big files such as videos to another drive."),
                qsTr("When there is at least 45 GB free, start this installer again and press Check again.")
            ]
        },
        "encryption": {
            title: qsTr("About the disk password"),
            intro: qsTr("Wild OS encrypts its part of the disk. Without the disk password or the recovery key, what is on it is unreadable, even to someone who takes the disk out."),
            sections: [
                { t: qsTr("The recovery key"), b: qsTr("A second way to unlock the disk. Save it to a USB stick or write it down at the end of the install, and keep it away from this computer.") },
                { t: qsTr("Not encrypting"), b: qsTr("Starts a little faster, but anyone who has your computer can read your files.") }
            ],
            steps: []
        }
    })
    readonly property bool log: Installer.helpTopic === "log"
    readonly property var page: log ? { title: qsTr("The installer's log"), intro: "", sections: [], steps: [] }
                                    : pages[Installer.helpTopic] || pages["general"]
    property bool open: false

    focus: true

    // One view serves every topic, so it slides in again each time.
    Connections {
        target: Installer
        function onHelpOpened() {
            flick.contentY = 0;
            help.open = true;
            close.forceActiveFocus(Qt.OtherFocusReason);
            if (help.log)
                toEnd.restart();
        }
        function onHelpClosed() {
            help.open = false;
        }
    }

    // The error is the last thing in the log, which is laid out in steps.
    Timer {
        id: toEnd
        interval: 500
    }

    // The sheet's own rounded shape, dimmed.
    Rectangle {
        anchors.fill: parent
        radius: 20
        color: Qt.rgba(5 / 255, 7 / 255, 12 / 255, 0.45)
        opacity: help.open ? 1 : 0
        Behavior on opacity {
            NumberAnimation { duration: UI.Style.motionNormal; easing: UI.Style.easeOut }
        }

        MouseArea {
            anchors.fill: parent
            onClicked: Installer.closeHelp()
            // The wheel would otherwise reach the page behind.
            onWheel: wheel => wheel.accepted = true
        }
    }

    Rectangle {
        id: panel
        width: help.log ? 640 : 430
        height: parent.height
        x: parent.width - width + (help.open ? 0 : 40)
        opacity: help.open ? 1 : 0
        Behavior on x {
            NumberAnimation { duration: UI.Style.motionNormal; easing: UI.Style.easeOut }
        }
        Behavior on opacity {
            NumberAnimation { duration: UI.Style.motionNormal; easing: UI.Style.easeOut }
        }
        color: UI.Style.ground
        topRightRadius: 20
        bottomRightRadius: 20
        border.width: 1
        border.color: UI.Style.borderSubtle
        Accessible.role: Accessible.Dialog
        Accessible.name: help.page.title

        MouseArea {
            anchors.fill: parent
        }

        Flickable {
            id: flick
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.bottom: close.top
            anchors.topMargin: 30
            anchors.bottomMargin: 18
            contentHeight: body.implicitHeight
            onContentHeightChanged: if (toEnd.running) contentY = Math.max(0, contentHeight - height)
            clip: true
            boundsBehavior: Flickable.StopAtBounds
            T.ScrollBar.vertical: UI.ScrollBar {
                policy: flick.contentHeight > flick.height ? T.ScrollBar.AlwaysOn : T.ScrollBar.AsNeeded
            }

            ColumnLayout {
                id: body
                x: 28
                width: flick.width - 56
                spacing: 14

                UI.Label {
                    Layout.fillWidth: true
                    text: help.page.title
                    size: 22
                    wrapMode: Text.Wrap
                    elide: Text.ElideNone
                    Accessible.role: Accessible.Heading
                }
                Words {
                    visible: text !== ""
                    text: help.page.intro
                }
                Repeater {
                    model: help.page.sections
                    delegate: ColumnLayout {
                        required property var modelData
                        Layout.fillWidth: true
                        spacing: 2
                        WHeading {
                            text: modelData.t
                        }
                        Words {
                            text: modelData.b
                        }
                    }
                }
                Repeater {
                    model: help.page.steps
                    delegate: RowLayout {
                        required property string modelData
                        required property int index
                        Layout.fillWidth: true
                        spacing: 10
                        Words {
                            Layout.fillWidth: false
                            Layout.preferredWidth: 18
                            Layout.alignment: Qt.AlignTop
                            text: (index + 1) + "."
                        }
                        Words {
                            text: modelData
                        }
                    }
                }
                TextEdit {
                    Layout.fillWidth: true
                    visible: help.log
                    text: help.log ? Installer.logText() : ""
                    readOnly: true
                    selectByMouse: true
                    wrapMode: TextEdit.Wrap
                    textFormat: TextEdit.PlainText
                    color: UI.Style.inkStatus
                    selectionColor: UI.Style.accentSelected
                    selectedTextColor: UI.Style.ink
                    font.family: "monospace"
                    font.pixelSize: 11
                    Accessible.name: help.page.title
                }
            }
        }

        WButton {
            id: close
            anchors.left: parent.left
            anchors.bottom: parent.bottom
            anchors.leftMargin: 28
            anchors.bottomMargin: 30
            focus: true
            text: qsTr("Close")
            onClicked: Installer.closeHelp()
            // The panel's text scrolls from the only thing in it that has
            // the keyboard.
            Keys.onPressed: event => {
                const page = flick.height - 40;
                const by = { [Qt.Key_Down]: 40, [Qt.Key_Up]: -40, [Qt.Key_PageDown]: page, [Qt.Key_PageUp]: -page }[event.key];
                if (by === undefined)
                    return;
                flick.contentY = Math.max(0, Math.min(flick.contentHeight - flick.height, flick.contentY + by));
                event.accepted = true;
            }
        }
    }

    component Words: UI.Label {
        Layout.fillWidth: true
        size: 13
        color: UI.Style.inkStatus
        wrapMode: Text.Wrap
        elide: Text.ElideNone
        lineHeight: 1.4
    }
}

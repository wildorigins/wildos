import QtQuick
import QtQuick.Dialogs
import QtWebEngine
import WildOS.UI as UI

// WhatsApp's own web page. Nothing here reads a chat or sends anything: it
// fits the page to the panel, and passes on what a browser would.
Item {
    id: page

    // From Messages: where the sign-in is kept, and the app's own words.
    required property string folder
    required property var words
    property bool narrow: false

    // "sign-in", "list", "chat", "side" or "other".
    property string stage: "sign-in"
    readonly property bool canGoBack: narrow && (stage === "chat" || stage === "side")
    readonly property bool holding: files.visible
    readonly property int unread: Number(/^\((\d+)/.exec(web.title)?.[1] ?? 0)
    property string wanted
    property bool failed: false
    // Before the update that brings the newer web engine, with the security
    // fixes that strangers' files and links need.
    readonly property bool old: Number(/Chrome\/(\d+)/.exec(profile.httpUserAgent)?.[1] ?? 0) < 134

    signal popUp(string title, string body, string picture)
    signal saved(bool ok)
    signal linkWanted(url address)

    // The last pop-up of each chat, to open that chat on a click.
    property var shown: ({})
    function answered(title: string): void {
        shown[title]?.click();
        delete shown[title];
    }
    // WhatsApp Web closes what is open on Escape by itself.
    function back(): void {
        web.forceActiveFocus();
        web.runJavaScript("document.activeElement?.blur(); document.dispatchEvent(new KeyboardEvent('keydown', { key: 'Escape', code: 'Escape', keyCode: 27, which: 27, bubbles: true }));");
        Qt.callLater(look);
    }
    function look(): void {
        web.runJavaScript(`window.wildFit?.(${narrow}) ?? ""`, WebEngineScript.ApplicationWorld, stage => {
            if (stage) {
                page.stage = stage;
            }
        });
    }
    onNarrowChanged: look()
    onActiveFocusChanged: if (activeFocus && !web.activeFocus) web.forceActiveFocus()

    WebEngineProfile {
        id: profile
        storageName: "whatsapp"
        offTheRecord: false
        persistentStoragePath: page.folder + "/profile"
        cachePath: page.folder + "/cache"
        httpCacheMaximumSize: 100 * 1024 * 1024
        persistentPermissionsPolicy: WebEngineProfile.StoreOnDisk
        // WhatsApp turns the engine away by its name, though the version is
        // one it takes. The version stays the true one.
        Component.onCompleted: {
            httpUserAgent = httpUserAgent.replace(/QtWebEngine\/\S+ /, "");
            if (!page.old) {
                // Its own banner asks for this, and is easy to miss.
                profile.queryPermission(page.address, WebEnginePermission.PermissionType.Notifications).grant();
                web.url = page.address;
            }
        }
        onPresentNotification: notification => {
            page.shown[notification.title] = notification;
            notification.show();
            page.popUp(notification.title, notification.message, "");
        }
        onDownloadRequested: download => download.accept()
        onDownloadFinished: download => page.saved(download.state === WebEngineDownloadRequest.DownloadCompleted)
    }
    property url address: "https://web.whatsapp.com/"

    WebEngineView {
        id: web
        anchors.fill: parent
        focus: true
        profile: profile
        backgroundColor: UI.Style.windowOpaque
        zoomFactor: page.narrow && (page.stage === "sign-in" || page.stage === "other") ? Math.max(0.5, Math.min(1, page.width / 625)) : 1
        settings.playbackRequiresUserGesture: false
        settings.screenCaptureEnabled: false
        settings.pdfViewerEnabled: false
        onNewWindowRequested: request => page.linkWanted(request.requestedUrl)
        onNavigationRequested: request => {
            const site = new URL(request.url.toString());
            if (request.isMainFrame && site.origin !== new URL(page.address.toString()).origin) {
                request.reject();
                page.linkWanted(request.url);
            }
        }
        onPermissionRequested: permission => {
            const kind = permission.permissionType;
            if (permission.origin.toString().replace(/\/$/, "") !== "https://web.whatsapp.com") {
                permission.deny();
            } else if (kind === WebEnginePermission.PermissionType.Notifications) {
                permission.grant();
            } else if (kind === WebEnginePermission.PermissionType.MediaAudioCapture) {
                ask.about = permission;
                page.wanted = page.words.microphone;
            } else if (kind === WebEnginePermission.PermissionType.MediaVideoCapture || kind === WebEnginePermission.PermissionType.MediaAudioVideoCapture) {
                ask.about = permission;
                page.wanted = page.words.camera;
            } else {
                permission.deny();
            }
        }
        onFileDialogRequested: request => {
            request.accepted = true;
            files.request = request;
            files.fileMode = request.mode === FileDialogRequest.FileModeOpenMultiple ? FileDialog.OpenFiles : FileDialog.OpenFile;
            files.open();
        }
        onLoadingChanged: info => {
            if (info.status === WebEngineView.LoadSucceededStatus) {
                page.failed = false;
            } else if (info.status === WebEngineView.LoadFailedStatus && info.errorCode !== -3) {
                page.failed = true;
            }
        }
        onRenderProcessTerminated: (status, code) => {
            if (status !== WebEngineView.NormalTerminationStatus) {
                page.failed = true;
            }
        }
        Component.onCompleted: {
            const fit = WebEngine.script();
            fit.name = "fit";
            fit.sourceUrl = Qt.resolvedUrl("fit.js");
            fit.injectionPoint = WebEngineScript.DocumentReady;
            fit.worldId = WebEngineScript.ApplicationWorld;
            userScripts.insert(fit);
        }
    }
    Timer {
        running: page.visible && !page.failed && !page.old
        repeat: true
        interval: 300
        triggeredOnStart: true
        onTriggered: page.look()
    }
    Timer {
        running: page.failed
        repeat: true
        interval: 20000
        onTriggered: web.reload()
    }

    FileDialog {
        id: files
        property var request
        onAccepted: request.dialogAccept(selectedFiles.map(file => decodeURIComponent(file.toString().replace(/^file:\/\//, ""))))
        onRejected: request.dialogReject()
    }

    Rectangle {
        anchors.fill: parent
        visible: page.failed || page.old
        color: UI.Style.windowOpaque
        Column {
            anchors.centerIn: parent
            width: Math.min(parent.width - 48, 300)
            spacing: 14
            UI.Label {
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.Wrap
                text: page.old ? page.words.old : page.words.failed
            }
            UI.Button {
                anchors.horizontalCenter: parent.horizontalCenter
                visible: !page.old
                text: page.words.again
                onClicked: web.reload()
            }
        }
    }

    Rectangle {
        id: ask
        property var about: null
        visible: about !== null
        width: parent.width
        height: question.height + 24
        color: UI.Style.surfaceRaised
        Rectangle {
            anchors.bottom: parent.bottom
            width: parent.width
            height: 1
            color: UI.Style.divider
        }
        Column {
            id: question
            x: 14
            y: 12
            width: parent.width - 28
            spacing: 10
            UI.Label {
                width: parent.width
                wrapMode: Text.Wrap
                text: page.wanted
            }
            Row {
                spacing: 8
                UI.Button {
                    size: "small"
                    kind: "primary"
                    text: page.words.allow
                    onClicked: {
                        ask.about.grant();
                        ask.about = null;
                    }
                }
                UI.Button {
                    size: "small"
                    text: page.words.refuse
                    onClicked: {
                        ask.about.deny();
                        ask.about = null;
                    }
                }
            }
        }
    }
}

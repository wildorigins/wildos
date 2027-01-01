import QtQuick
import QtWebEngine
import WildOS.MailWeb

// The engine's own view. MailWeb makes it and lets it go, a while after the
// message that showed it has gone: a script still running then would take
// Qt down with it, as it looks for the view's place in the window to answer.
WebEngineView {
    id: web

    // The WebBody it is in.
    property Item owner: null
    // Before everything the page script says, and nothing in the message
    // could know it.
    readonly property string word: "wildos" + Math.random().toString(36).slice(2) + Math.random().toString(36).slice(2) + ":"

    profile: MailWeb.profile
    settings.javascriptEnabled: false
    settings.localStorageEnabled: false
    settings.localContentCanAccessRemoteUrls: false
    settings.localContentCanAccessFileUrls: false
    settings.pluginsEnabled: false
    settings.errorPageEnabled: false
    settings.webGLEnabled: false
    settings.showScrollBars: false
    settings.dnsPrefetchEnabled: false
    settings.hyperlinkAuditingEnabled: false
    settings.focusOnNavigationEnabled: false
    settings.linksIncludedInFocusChain: false
    settings.touchIconsEnabled: false
    settings.fullScreenSupportEnabled: false

    Component.onCompleted: userScripts.collection = [{
        name: "wildos",
        sourceCode: MailWeb.script(word),
        injectionPoint: WebEngineScript.DocumentReady,
        worldId: WebEngineScript.ApplicationWorld
    }]

    onJavaScriptConsoleMessage: (level, message, line, source) => {
        if (owner && message.startsWith(word)) {
            const [kind, ...values] = JSON.parse(message.slice(word.length));
            owner.heard(kind, values);
        }
    }
    // It only ever goes where Mail sends it.
    onNavigationRequested: request => {
        if (!owner || request.url.toString() !== (owner.page?.address ?? "").toString()) {
            request.reject();
        }
    }
    onNewWindowRequested: () => {}
    onContextMenuRequested: request => request.accepted = true
    onPermissionRequested: permission => permission.deny()
    onRenderProcessTerminated: status => {
        if (owner && status !== WebEngineView.NormalTerminationStatus) {
            owner.broken = true;
        }
    }
}

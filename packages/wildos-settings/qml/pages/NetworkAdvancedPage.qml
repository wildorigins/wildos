import QtQuick
import QtCore
import QtQuick.Dialogs
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// Advanced network settings, laid out as SettingsNetwork.dc.html: VPN and
// saved Wi-Fi networks on the left, the network in use and the proxy on the
// right. "See all" and qsTr("Hardware details") open inside this page and stack
// in the breadcrumb, as Printers does.
//
// Everything shown is bound to NetworkSettings, which outlives the page, so
// coming back to it rebuilds the same thing; nothing here is set up once
// and kept.
PageScroll {
    id: page

    // "", "saved" or "hardware"
    property string view: ""
    readonly property int depth: view.length > 0 ? 2 : 1
    readonly property var subTitles: view === "saved" ? [qsTr("Saved Wi-Fi networks")] : view === "hardware" ? [qsTr("Hardware details")] : []

    function back() {
        if (view.length > 0) {
            view = "";
            return true;
        }
        return false;
    }

    readonly property var current: NetworkSettings.current
    readonly property bool connected: current.uuid !== undefined
    readonly property string busy: NetworkSettings.busy

    // A choice that needs more typed before it is saved.
    property bool customDnsOpen: false
    property string proxyEditing: ""
    readonly property string dnsShown: customDnsOpen ? "custom" : (current.dns || "automatic")
    readonly property string proxyShown: proxyEditing.length > 0 ? proxyEditing : NetworkSettings.proxy.mode

    // Keeps "Connected 2 h 14 min" and "Last used" true while the page is
    // open, and catches changes NetworkManager makes without a signal.
    property date now: new Date()
    Timer {
        interval: 5000
        running: true
        repeat: true
        onTriggered: {
            page.now = new Date();
            NetworkSettings.refresh();
        }
    }

    Component.onCompleted: NetworkSettings.refresh()

    function duration(ms) {
        const minutes = Math.floor(ms / 60000);
        if (minutes < 1) {
            return qsTr("just now");
        }
        const hours = Math.floor(minutes / 60);
        if (hours === 0) {
            return qsTr("%1 min").arg(minutes);
        }
        return minutes % 60 === 0 ? qsTr("%1 h").arg(hours) : qsTr("%1 h %2 min").arg(hours).arg(minutes % 60);
    }

    function vpnDescription(vpn) {
        page.now;
        if (vpn.state === "on") {
            return vpn.since > 0 ? qsTr("%1. Connected %2").arg(vpn.kind).arg(duration(Date.now() - vpn.since)) : qsTr("%1. Connected").arg(vpn.kind);
        }
        if (vpn.state === "connecting") {
            return qsTr("%1. Connecting").arg(vpn.kind);
        }
        if (vpn.state === "dropped") {
            return qsTr("%1. Dropped, so the internet is blocked until it connects again").arg(vpn.kind);
        }
        return vpn.server.length > 0 ? vpn.kind + ". " + vpn.server : vpn.kind;
    }

    function lastUsed(ms) {
        page.now;
        if (!ms) {
            return qsTr("Not used yet");
        }
        const then = new Date(ms);
        const today = new Date();
        const midnight = new Date(today.getFullYear(), today.getMonth(), today.getDate());
        const days = Math.ceil((midnight - new Date(then.getFullYear(), then.getMonth(), then.getDate())) / 86400000);
        if (days <= 0) {
            return qsTr("Last used today");
        }
        if (days === 1) {
            return qsTr("Last used yesterday");
        }
        if (days < 7) {
            return qsTr("Last used %1 days ago").arg(days);
        }
        if (days < 14) {
            return qsTr("Last used last week");
        }
        if (days < 31) {
            return qsTr("Last used %1 weeks ago").arg(Math.floor(days / 7));
        }
        if (days < 365) {
            return qsTr("Last used in %1").arg(Format.months[then.getMonth()]);
        }
        return qsTr("Last used over a year ago");
    }

    function wifiDescription(net) {
        const parts = [];
        if (net.active) {
            parts.push(qsTr("Connected"));
        } else if (net.connecting) {
            parts.push(qsTr("Connecting"));
        }
        if (net.metered) {
            parts.push(qsTr("Metered"));
        }
        if (net.active) {
            if (net.autoconnect) {
                parts.push(qsTr("Joins automatically"));
            }
        } else if (!net.connecting) {
            parts.push(lastUsed(net.lastUsed));
        }
        return parts.join(". ");
    }

    function speedText(kbits) {
        if (!kbits) {
            return "";
        }
        if (kbits < 1000000) {
            return qsTr("%1 Mbps").arg(Math.round(kbits / 1000));
        }
        const gbps = Number((kbits / 1000000).toFixed(1));
        return qsTr("%1 Gbps").arg(gbps.toLocaleString(Qt.locale(), "f", gbps % 1 === 0 ? 0 : 1));
    }

    function frequencyText(mhz) {
        if (!mhz) {
            return "";
        }
        const band = mhz >= 5925 ? qsTr("6 GHz") : mhz >= 4900 ? qsTr("5 GHz") : qsTr("2.4 GHz");
        return qsTr("%1, %2 MHz").arg(band).arg(mhz);
    }

    readonly property string dnsDescription: {
        if (dnsShown === "automatic") {
            return qsTr("From the network, so your provider can see the sites you visit");
        }
        if (dnsShown === "custom" && !current.dnsEncrypted) {
            return qsTr("Not encrypted unless each server has its name after #");
        }
        if (dnsShown === "adguard") {
            return qsTr("Encrypted, and most ads and trackers are blocked in every app");
        }
        return qsTr("Encrypted, so your provider can't see the sites you visit");
    }

    readonly property string killSwitchDescription: {
        if (!NetworkSettings.killSwitch) {
            return qsTr("Block the internet if the VPN drops");
        }
        if (NetworkSettings.killSwitchState === "blocking") {
            return qsTr("The VPN dropped, so the internet is blocked until it connects again or you turn it off");
        }
        if (NetworkSettings.killSwitchState === "mullvad") {
            return qsTr("The Mullvad app's own kill switch is guarding its connection");
        }
        return qsTr("Block the internet if the VPN drops");
    }

    Connections {
        target: NetworkSettings
        function onDone(title, message) {
            notice.show(title, message, false);
        }
        function onFailed(title, reason) {
            notice.show(title, reason, true);
            page.customDnsOpen = false;
        }
    }

    Notice {
        id: notice
    }

    GridLayout {
        Layout.fillWidth: true
        visible: page.view === ""
        columns: width >= 820 ? 2 : 1
        columnSpacing: 20
        rowSpacing: Metrics.sectionGap

        ColumnLayout {
            Layout.fillWidth: true
            Layout.preferredWidth: 1
            Layout.alignment: Qt.AlignTop
            spacing: 18

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 10

                SectionTitle {
                    text: "VPN"
                }

                UI.Card {
                    Layout.fillWidth: true

                    Column {
                        width: parent.width

                        Repeater {
                            model: NetworkSettings.vpns

                            UI.SettingRow {
                                id: vpnRow
                                required property var modelData
                                readonly property bool wanted: modelData.state !== "off"
                                readonly property bool up: modelData.state === "on"

                                minHeight: 58
                                title: modelData.name
                                description: page.vpnDescription(modelData)
                                descriptionColor: modelData.state === "dropped" ? UI.Style.warning : UI.Style.inkMuted
                                leading: Rectangle {
                                    width: 34
                                    height: 34
                                    radius: 9
                                    color: vpnRow.up ? UI.Style.successSoft : UI.Style.surfaceTile

                                    UI.Icon {
                                        anchors.centerIn: parent
                                        name: "lock"
                                        size: 16
                                        strokeWidth: 1.8
                                        color: vpnRow.up ? UI.Style.success : UI.Style.iconInk
                                    }
                                }

                                UI.LinkButton {
                                    anchors.verticalCenter: parent.verticalCenter
                                    text: qsTr("Options")
                                    enabled: page.busy.length === 0
                                    Accessible.name: qsTr("Options for %1").arg(vpnRow.modelData.name)
                                    onClicked: vpnOptionsDialog.ask(vpnRow.modelData)
                                }

                                UI.LinkButton {
                                    anchors.verticalCenter: parent.verticalCenter
                                    text: qsTr("Remove")
                                    enabled: page.busy.length === 0
                                    Accessible.name: qsTr("Remove %1").arg(vpnRow.modelData.name)
                                    onClicked: {
                                        removeVpnDialog.uuid = vpnRow.modelData.uuid;
                                        removeVpnDialog.name = vpnRow.modelData.name;
                                        removeVpnDialog.open();
                                    }
                                }

                                // Here rather than in the row's status, which
                                // would put Remove between On and its switch.
                                UI.Label {
                                    anchors.verticalCenter: parent.verticalCenter
                                    text: vpnRow.wanted ? qsTr("On") : qsTr("Off")
                                    size: 12
                                    color: UI.Style.inkMuted
                                }

                                UI.Toggle {
                                    anchors.verticalCenter: parent.verticalCenter
                                    checked: vpnRow.wanted
                                    Accessible.name: qsTr("Connect to %1").arg(vpnRow.modelData.name)
                                    onToggled: NetworkSettings.setVpnActive(vpnRow.modelData.uuid, checked)
                                }
                            }
                        }

                        UI.SettingRow {
                            minHeight: 58
                            title: qsTr("Add a VPN")
                            description: qsTr("Import a WireGuard or OpenVPN file, or type the details")

                            UI.Button {
                                anchors.verticalCenter: parent.verticalCenter
                                text: qsTr("Add")
                                busy: page.busy === "import"
                                enabled: page.busy.length === 0
                                onClicked: addVpnDialog.add()
                            }
                        }

                        UI.SettingRow {
                            minHeight: 58
                            title: qsTr("Kill switch")
                            description: page.killSwitchDescription
                            descriptionColor: NetworkSettings.killSwitchState === "blocking" ? UI.Style.warning : UI.Style.inkMuted
                            status: NetworkSettings.killSwitch ? qsTr("On") : qsTr("Off")

                            UI.Toggle {
                                anchors.verticalCenter: parent.verticalCenter
                                checked: NetworkSettings.killSwitch
                                enabled: page.busy.length === 0
                                Accessible.name: qsTr("VPN kill switch")
                                onToggled: NetworkSettings.setKillSwitch(checked)
                            }
                        }
                    }
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 10

                SectionTitle {
                    text: qsTr("Saved Wi-Fi networks")
                }

                UI.Card {
                    Layout.fillWidth: true

                    Column {
                        width: parent.width

                        Repeater {
                            model: NetworkSettings.savedWifi.slice(0, 3)

                            SavedNetworkRow {
                                required property var modelData
                                network: modelData
                                description: page.wifiDescription(modelData)
                            }
                        }

                        UI.SettingRow {
                            visible: NetworkSettings.savedWifi.length === 0
                            minHeight: 46
                            title: qsTr("No saved networks")
                            description: qsTr("Networks you join are remembered here")
                        }

                        UI.SettingRow {
                            visible: NetworkSettings.savedWifi.length > 3
                            minHeight: 44
                            title: qsTr("See all %1 networks").arg(NetworkSettings.savedWifi.length)
                            chevron: true
                            onClicked: page.view = "saved"
                        }

                        UI.SettingRow {
                            minHeight: 58
                            title: qsTr("Use a new private address every time I connect")
                            description: qsTr("For every Wi-Fi network. Some home routers run out of addresses with this on.")
                            status: NetworkSettings.wifiNewAddress ? qsTr("On") : qsTr("Off")

                            UI.Toggle {
                                anchors.verticalCenter: parent.verticalCenter
                                checked: NetworkSettings.wifiNewAddress
                                enabled: page.busy.length === 0
                                Accessible.name: qsTr("Use a new private address every time I connect")
                                onToggled: NetworkSettings.setWifiNewAddress(checked)
                            }
                        }

                        UI.SettingRow {
                            minHeight: 58
                            title: qsTr("Notice sign-in pages")
                            description: qsTr("For hotel and café Wi-Fi. Asks wildos.io each time you join a network, and sends nothing about you.")
                            status: NetworkSettings.signInCheck ? qsTr("On") : qsTr("Off")

                            UI.Toggle {
                                anchors.verticalCenter: parent.verticalCenter
                                checked: NetworkSettings.signInCheck
                                enabled: page.busy.length === 0
                                Accessible.name: qsTr("Notice sign-in pages")
                                onToggled: NetworkSettings.setSignInCheck(checked)
                            }
                        }
                    }
                }
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.preferredWidth: 1
            Layout.alignment: Qt.AlignTop
            spacing: 18

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 10

                SectionTitle {
                    text: page.connected ? page.current.name : qsTr("Network in use")
                }

                UI.Card {
                    Layout.fillWidth: true

                    Column {
                        width: parent.width

                        UI.SettingRow {
                            visible: !page.connected
                            minHeight: 52
                            title: qsTr("Not connected")
                            description: qsTr("Connect to a network to change its address, DNS and other settings here")
                        }

                        UI.SettingRow {
                            visible: page.connected
                            minHeight: 52
                            title: qsTr("IP address")
                            description: page.current.manual ? qsTr("%1, set by you").arg(page.current.address || qsTr("No address yet")) : qsTr("%1, set automatically").arg(page.current.address || qsTr("No address yet"))

                            UI.Button {
                                anchors.verticalCenter: parent.verticalCenter
                                text: qsTr("Edit")
                                busy: page.busy === "address"
                                enabled: page.busy.length === 0
                                onClicked: ipDialog.open()
                            }
                        }

                        UI.SettingRow {
                            visible: page.connected
                            minHeight: 52
                            title: "DNS"
                            description: page.dnsDescription

                            UI.ComboBox {
                                id: dnsBox
                                anchors.verticalCenter: parent.verticalCenter
                                Accessible.name: qsTr("DNS server")
                                enabled: page.busy.length === 0 || page.busy === "dns"
                                model: [
                                    { value: "automatic", text: qsTr("Automatic") },
                                    { value: "quad9", text: qsTr("Quad9 encrypted") },
                                    { value: "cloudflare", text: qsTr("Cloudflare encrypted") },
                                    { value: "adguard", text: qsTr("AdGuard encrypted") },
                                    { value: "custom", text: qsTr("Custom") }
                                ]
                                currentIndex: model.findIndex(o => o.value === page.dnsShown)
                                onActivated: index => {
                                    const choice = valueAt(index);
                                    if (choice === "custom") {
                                        customDnsField.text = page.current.dnsCustom || "";
                                        page.customDnsOpen = true;
                                        customDnsField.forceActiveFocus();
                                    } else {
                                        page.customDnsOpen = false;
                                        if (choice !== page.current.dns) {
                                            NetworkSettings.setDns(choice);
                                        }
                                    }
                                }
                            }
                        }

                        UI.SettingRow {
                            visible: page.connected && page.dnsShown === "custom"
                            minHeight: 52
                            title: qsTr("DNS servers")
                            description: customDnsField.text.length > 0 ? NetworkSettings.checkCustomDns(customDnsField.text)
                                : qsTr("Separate them with commas. Add #name after an address to encrypt it, as in 9.9.9.9#dns.quad9.net")
                            descriptionColor: customDnsField.text.length > 0 ? UI.Style.danger : UI.Style.inkMuted

                            UI.TextField {
                                id: customDnsField
                                anchors.verticalCenter: parent.verticalCenter
                                width: 200
                                placeholderText: qsTr("Addresses")
                                Accessible.name: qsTr("DNS servers")
                                Component.onCompleted: text = page.current.dnsCustom || ""
                                onAccepted: dnsSave.clicked()
                            }

                            UI.Button {
                                id: dnsSave
                                anchors.verticalCenter: parent.verticalCenter
                                text: qsTr("Save")
                                kind: "primary"
                                busy: page.busy === "dns"
                                enabled: page.busy.length === 0 && NetworkSettings.checkCustomDns(customDnsField.text).length === 0
                                    && (page.customDnsOpen || customDnsField.text !== page.current.dnsCustom)
                                onClicked: {
                                    if (!enabled) {
                                        return;
                                    }
                                    page.customDnsOpen = false;
                                    NetworkSettings.setDns("custom", customDnsField.text);
                                }
                            }
                        }

                        UI.SettingRow {
                            visible: page.connected
                            minHeight: 52
                            title: qsTr("Private hardware address")
                            description: page.current.privateKept ? qsTr("A random address of its own for this network") : qsTr("A new random address every time you connect")
                            status: page.current.privateAddress ? qsTr("On") : qsTr("Off")

                            UI.Toggle {
                                anchors.verticalCenter: parent.verticalCenter
                                checked: page.current.privateAddress === true
                                enabled: page.busy.length === 0 && page.current.fixedAddress !== true
                                Accessible.name: qsTr("Private hardware address")
                                onToggled: NetworkSettings.setPrivateAddress(checked)
                            }
                        }

                        UI.SettingRow {
                            visible: page.connected
                            minHeight: 52
                            title: qsTr("Metered connection")
                            description: qsTr("Holds back big downloads and updates")
                            status: page.current.metered ? qsTr("On") : qsTr("Off")

                            UI.Toggle {
                                anchors.verticalCenter: parent.verticalCenter
                                checked: page.current.metered === true
                                enabled: page.busy.length === 0
                                Accessible.name: qsTr("Metered connection")
                                onToggled: NetworkSettings.setMetered(checked)
                            }
                        }

                        UI.SettingRow {
                            visible: page.connected
                            minHeight: 52
                            title: qsTr("Hardware details")
                            description: qsTr("Speed, frequency, IPv6 and MAC address")
                            chevron: true
                            onClicked: page.view = "hardware"
                        }
                    }
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 10

                SectionTitle {
                    text: "Proxy"
                }

                UI.Card {
                    Layout.fillWidth: true

                    Column {
                        width: parent.width

                        UI.SettingRow {
                            minHeight: 52
                            title: qsTr("Use a proxy server")
                            description: qsTr("Usually only needed at work or school")

                            UI.ComboBox {
                                anchors.verticalCenter: parent.verticalCenter
                                Accessible.name: "Proxy"
                                model: [
                                    { value: "off", text: qsTr("Off") },
                                    { value: "automatic", text: qsTr("Find automatically") },
                                    { value: "script", text: qsTr("Setup script") },
                                    { value: "manual", text: qsTr("Manual") }
                                ]
                                currentIndex: model.findIndex(o => o.value === page.proxyShown)
                                onActivated: index => {
                                    const mode = valueAt(index);
                                    if (mode === "manual" || mode === "script") {
                                        proxyHost.text = NetworkSettings.proxy.host || "";
                                        proxyPort.text = NetworkSettings.proxy.port > 0 ? "" + NetworkSettings.proxy.port : "";
                                        proxyScript.text = NetworkSettings.proxy.script || "";
                                        page.proxyEditing = mode;
                                    } else {
                                        page.proxyEditing = "";
                                        NetworkSettings.setProxy(mode);
                                    }
                                }
                            }
                        }

                        UI.SettingRow {
                            visible: page.proxyShown === "manual"
                            minHeight: 52
                            title: qsTr("Proxy server")

                            UI.TextField {
                                id: proxyHost
                                anchors.verticalCenter: parent.verticalCenter
                                width: 170
                                placeholderText: qsTr("Address")
                                Accessible.name: qsTr("Proxy address")
                                Component.onCompleted: text = NetworkSettings.proxy.host || ""
                                onTextEdited: page.proxyEditing = "manual"
                                onAccepted: proxySave.clicked()
                            }

                            UI.TextField {
                                id: proxyPort
                                anchors.verticalCenter: parent.verticalCenter
                                width: 76
                                placeholderText: qsTr("Port")
                                Accessible.name: qsTr("Proxy port")
                                validator: IntValidator { bottom: 1; top: 65535 }
                                Component.onCompleted: text = NetworkSettings.proxy.port > 0 ? "" + NetworkSettings.proxy.port : ""
                                onTextEdited: page.proxyEditing = "manual"
                                onAccepted: proxySave.clicked()
                            }

                            UI.Button {
                                id: proxySave
                                anchors.verticalCenter: parent.verticalCenter
                                text: qsTr("Save")
                                kind: "primary"
                                visible: page.proxyEditing === "manual"
                                enabled: proxyHost.text.trim().length > 0 && parseInt(proxyPort.text) > 0
                                onClicked: {
                                    if (!enabled) {
                                        return;
                                    }
                                    NetworkSettings.setProxy("manual", proxyHost.text.trim(), parseInt(proxyPort.text));
                                    page.proxyEditing = "";
                                }
                            }
                        }

                        UI.SettingRow {
                            visible: page.proxyShown === "script"
                            minHeight: 52
                            title: qsTr("Script address")

                            UI.TextField {
                                id: proxyScript
                                anchors.verticalCenter: parent.verticalCenter
                                width: 220
                                placeholderText: qsTr("For example http://wpad/proxy.pac")
                                Accessible.name: qsTr("Setup script address")
                                Component.onCompleted: text = NetworkSettings.proxy.script || ""
                                onTextEdited: page.proxyEditing = "script"
                                onAccepted: scriptSave.clicked()
                            }

                            UI.Button {
                                id: scriptSave
                                anchors.verticalCenter: parent.verticalCenter
                                text: qsTr("Save")
                                kind: "primary"
                                visible: page.proxyEditing === "script"
                                enabled: proxyScript.text.trim().length > 0
                                onClicked: {
                                    if (!enabled) {
                                        return;
                                    }
                                    NetworkSettings.setProxy("script", "", 0, proxyScript.text.trim());
                                    page.proxyEditing = "";
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    UI.Card {
        Layout.fillWidth: true
        visible: page.view === "saved"

        Column {
            width: parent.width

            Repeater {
                model: page.view === "saved" ? NetworkSettings.savedWifi : []

                SavedNetworkRow {
                    required property var modelData
                    network: modelData
                    description: page.wifiDescription(modelData)
                }
            }

            UI.SettingRow {
                visible: NetworkSettings.savedWifi.length === 0
                minHeight: 46
                title: qsTr("No saved networks")
                description: qsTr("Networks you join are remembered here")
            }
        }
    }

    UI.Card {
        Layout.fillWidth: true
        visible: page.view === "hardware"

        Column {
            width: parent.width

            Repeater {
                model: {
                    const c = page.current;
                    const rows = [];
                    if (!page.connected) {
                        return [{ title: qsTr("Not connected"), value: "" }];
                    }
                    rows.push({ title: qsTr("Connection"), value: c.wifi ? "Wi-Fi" : "Ethernet" });
                    if (c.speed) {
                        rows.push({ title: qsTr("Speed"), value: page.speedText(c.speed) });
                    }
                    if (c.frequency) {
                        rows.push({ title: qsTr("Frequency"), value: page.frequencyText(c.frequency) });
                    }
                    if (c.address) {
                        rows.push({ title: qsTr("IPv4 address"), value: c.address + "/" + c.prefix });
                    }
                    if (c.gateway) {
                        rows.push({ title: qsTr("Default gateway"), value: c.gateway });
                    }
                    rows.push({ title: qsTr("IPv6 address"), value: c.ipv6 && c.ipv6.length > 0 ? c.ipv6.join("\n") : qsTr("None") });
                    if (c.dnsServers && c.dnsServers.length > 0) {
                        rows.push({ title: qsTr("DNS servers"), value: c.dnsServers.join("\n") });
                    }
                    if (c.mac) {
                        rows.push({ title: qsTr("MAC address"), value: c.mac });
                    }
                    if (c.permanentMac && c.permanentMac !== c.mac) {
                        rows.push({ title: qsTr("Built-in MAC address"), value: c.permanentMac });
                    }
                    if (c.interface) {
                        rows.push({ title: qsTr("Device"), value: c.interface });
                    }
                    return rows;
                }

                UI.SettingRow {
                    id: detailRow
                    required property var modelData
                    minHeight: 46
                    title: modelData.title
                    Accessible.description: modelData.value

                    UI.Label {
                        anchors.verticalCenter: parent.verticalCenter
                        text: detailRow.modelData.value
                        // Several addresses go one to a line.
                        wrapMode: Text.Wrap
                        size: 13
                        horizontalAlignment: Text.AlignRight
                    }
                }
            }
        }
    }

    // An inline component cannot see this page's ids, so the row is handed
    // its wording.
    component SavedNetworkRow: UI.SettingRow {
        id: savedRow

        property var network: ({})

        minHeight: 46
        title: network.name || ""

        UI.LinkButton {
            anchors.verticalCenter: parent.verticalCenter
            text: qsTr("Options")
            enabled: NetworkSettings.busy.length === 0
            Accessible.name: qsTr("Options for %1").arg(savedRow.network.name)
            onClicked: wifiOptionsDialog.ask(savedRow.network)
        }

        UI.LinkButton {
            anchors.verticalCenter: parent.verticalCenter
            text: qsTr("Forget")
            enabled: NetworkSettings.busy.length === 0
            Accessible.name: qsTr("Forget %1").arg(savedRow.network.name)
            onClicked: NetworkSettings.forget(savedRow.network.uuid)
        }
    }

    UI.Dialog {
        id: wifiOptionsDialog

        property string uuid: ""
        property bool inUse: false
        property bool wasPrivate: false

        function ask(network: var): void {
            uuid = network.uuid;
            inUse = network.active;
            wasPrivate = network.privateAddress;
            wifiPrivate.checked = wasPrivate;
            title = network.name;
            wifiAuto.checked = network.autoconnect;
            open();
        }

        UI.SettingRow {
            Layout.fillWidth: true
            Layout.leftMargin: -18
            Layout.rightMargin: -18
            divider: false
            title: qsTr("Connect automatically")

            UI.Toggle {
                id: wifiAuto
                anchors.verticalCenter: parent.verticalCenter
                Accessible.name: qsTr("Connect automatically")
            }
        }

        // The network in use has this further up the page. Here it can be
        // switched off for one that turns private addresses away.
        UI.SettingRow {
            Layout.fillWidth: true
            Layout.leftMargin: -18
            Layout.rightMargin: -18
            visible: !wifiOptionsDialog.inUse
            divider: false
            title: qsTr("Private hardware address")

            UI.Toggle {
                id: wifiPrivate
                anchors.verticalCenter: parent.verticalCenter
                Accessible.name: qsTr("Private hardware address")
            }
        }

        buttons: [
            UI.Button {
                text: qsTr("Save")
                kind: "primary"
                onClicked: {
                    wifiOptionsDialog.close();
                    NetworkSettings.setWifiOptions(wifiOptionsDialog.uuid, wifiAuto.checked,
                                                   !wifiOptionsDialog.inUse && wifiPrivate.checked !== wifiOptionsDialog.wasPrivate, wifiPrivate.checked);
                }
            },
            UI.Button {
                text: qsTr("Cancel")
                onClicked: wifiOptionsDialog.close()
            }
        ]
    }

    UI.Dialog {
        id: removeVpnDialog

        property string uuid: ""
        property string name: ""

        title: qsTr("Remove %1?").arg(name)
        text: qsTr("If it is on, it disconnects. To add it again you need the file or the details from your VPN provider.")
        buttons: [
            UI.Button {
                text: qsTr("Remove")
                kind: "primary"
                onClicked: {
                    removeVpnDialog.close();
                    NetworkSettings.removeVpn(removeVpnDialog.uuid);
                }
            },
            UI.Button {
                text: qsTr("Cancel")
                onClicked: removeVpnDialog.close()
            }
        ]
    }

    Connections {
        target: NetworkSettings
        function onVpnUserNeeded(uuid, name) {
            vpnOptionsDialog.ask({ uuid: uuid, name: name, kind: "", user: "", usesUser: true, remembers: true, autoStart: false });
        }
        function onVpnSecrets(uuid, secrets) {
            addVpnDialog.reveal(uuid, secrets);
        }
        function onVpnEdited(uuid) {
            if (addVpnDialog.uuid === uuid) {
                addVpnDialog.close();
            }
        }
        function onVpnNotEdited(uuid, reason) {
            if (addVpnDialog.uuid === uuid) {
                addVpnDialog.refusal = reason;
            }
        }
    }

    UI.Dialog {
        id: vpnOptionsDialog

        property string uuid: ""
        property bool usesUser: false
        property var vpn: ({})

        function ask(vpn: var): void {
            vpnOptionsDialog.vpn = vpn;
            uuid = vpn.uuid;
            title = vpn.name;
            usesUser = vpn.usesUser;
            vpnTitle.text = vpn.name;
            vpnUser.text = vpn.user;
            vpnRemember.checked = vpn.remembers;
            vpnAuto.checked = vpn.autoStart;
            open();
            if (usesUser) {
                vpnUser.forceActiveFocus();
            }
        }

        function save(): void {
            close();
            const options = { autoStart: vpnAuto.checked && vpnAuto.enabled };
            const name = vpnTitle.text.trim();
            if (name.length > 0 && name !== title) {
                options.name = name;
            }
            if (usesUser) {
                options.user = vpnUser.text.trim();
                options.remember = vpnRemember.checked;
            }
            NetworkSettings.setVpnOptions(uuid, options);
        }

        text: usesUser ? qsTr("The username your VPN provider or workplace gave you. The password is asked for when you connect.") : ""

        FieldLabel {
            text: qsTr("Name")
        }

        UI.TextField {
            id: vpnTitle
            Accessible.name: qsTr("Name")
            Layout.fillWidth: true
            onAccepted: vpnOptionsDialog.save()
        }

        FieldLabel {
            visible: vpnOptionsDialog.usesUser
            text: qsTr("Username")
        }

        UI.TextField {
            id: vpnUser
            visible: vpnOptionsDialog.usesUser
            Accessible.name: qsTr("Username")
            Layout.fillWidth: true
            onAccepted: vpnOptionsDialog.save()
        }

        UI.SettingRow {
            visible: vpnOptionsDialog.usesUser
            Layout.fillWidth: true
            // In line with the field above, which has no side padding.
            Layout.leftMargin: -18
            Layout.rightMargin: -18
            divider: false
            title: qsTr("Remember the password")
            description: qsTr("Kept from the next time you type it")

            UI.Toggle {
                id: vpnRemember
                anchors.verticalCenter: parent.verticalCenter
                onCheckedChanged: {
                    if (!checked) {
                        vpnAuto.checked = false;
                    }
                }
                Accessible.name: qsTr("Remember the password")
            }
        }

        UI.SettingRow {
            Layout.fillWidth: true
            // In line with the field above, which has no side padding.
            Layout.leftMargin: -18
            Layout.rightMargin: -18
            divider: false
            title: qsTr("Connect automatically")
            description: vpnAuto.enabled ? qsTr("Each time this PC goes online, from when it starts") : qsTr("Needs the password to be remembered")

            UI.Toggle {
                id: vpnAuto
                anchors.verticalCenter: parent.verticalCenter
                enabled: !vpnOptionsDialog.usesUser || vpnRemember.checked
                Accessible.name: qsTr("Connect automatically")
            }
        }

        UI.SettingRow {
            visible: vpnOptionsDialog.vpn.kind === "WireGuard" || vpnOptionsDialog.vpn.kind === "OpenVPN"
            Layout.fillWidth: true
            Layout.leftMargin: -18
            Layout.rightMargin: -18
            divider: false
            title: qsTr("Connection details")
            description: vpnOptionsDialog.vpn.kind === "WireGuard" ? qsTr("Server, keys, addresses and DNS") : qsTr("Server and DNS")
            chevron: true
            onClicked: {
                vpnOptionsDialog.close();
                addVpnDialog.edit(vpnOptionsDialog.vpn);
            }
        }

        buttons: [
            UI.Button {
                text: qsTr("Save")
                kind: "primary"
                onClicked: vpnOptionsDialog.save()
            },
            UI.Button {
                text: qsTr("Cancel")
                onClicked: vpnOptionsDialog.close()
            }
        ]
    }

    // Adding a VPN, and changing what is inside one already there: the same
    // form, with the saved details in it. The saved keys are fetched only when
    // asked for. A secret left as it was is not in what is sent, and stays.
    UI.Dialog {
        id: addVpnDialog

        property bool typing: false
        // The VPN being changed, or empty while adding one.
        property string uuid: ""
        property string vpnKind: ""
        property bool usesPassword: false
        property bool hasPresharedKey: false
        property bool morePeers: false
        property bool revealed: false
        // Why NetworkManager turned the last try down.
        property string refusal: ""
        readonly property bool editing: uuid.length > 0
        readonly property bool openVpn: vpnKind === "openvpn"

        readonly property var details: {
            const d = {
                endpoint: vpnEndpoint.text,
                dns: vpnDns.text
            };
            if (editing) {
                d.kind = vpnKind;
            } else {
                d.name = vpnName.text;
            }
            if (openVpn) {
                if (vpnPassword.text.length > 0) {
                    d.password = vpnPassword.text;
                }
                return d;
            }
            d.publicKey = vpnPublicKey.text;
            d.address = vpnAddress.text;
            if (!editing || revealed || vpnPrivateKey.text.length > 0) {
                d.privateKey = vpnPrivateKey.text;
            }
            if (editing) {
                d.allowedIps = vpnAllowed.text;
                if (revealed || vpnPresharedKey.text.length > 0) {
                    d.presharedKey = vpnPresharedKey.text;
                }
            }
            return d;
        }
        readonly property string problem: !typing ? "" : editing ? NetworkSettings.checkVpnEdit(details) : NetworkSettings.checkWireGuard(details)
        readonly property bool started: editing || vpnName.text.length > 0 || vpnEndpoint.text.length > 0 || vpnPublicKey.text.length > 0
            || vpnPrivateKey.text.length > 0 || vpnAddress.text.length > 0

        function clear(): void {
            for (const field of [vpnName, vpnEndpoint, vpnPublicKey, vpnPrivateKey, vpnPresharedKey, vpnAddress, vpnDns, vpnAllowed, vpnPassword]) {
                field.text = "";
                field.revealed = false;
            }
            uuid = "";
            vpnKind = "";
            refusal = "";
            revealed = false;
        }

        function add(): void {
            clear();
            title = qsTr("Add a VPN");
            typing = false;
            open();
        }

        function edit(vpn: var): void {
            const saved = NetworkSettings.vpnDetails(vpn.uuid);
            if (!saved.kind) {
                return;
            }
            clear();
            title = vpn.name;
            vpnKind = saved.kind;
            usesPassword = vpn.usesUser && vpn.remembers;
            hasPresharedKey = saved.hasPresharedKey === true;
            morePeers = saved.morePeers === true;
            vpnEndpoint.text = saved.endpoint;
            vpnDns.text = saved.dns;
            vpnPublicKey.text = saved.publicKey || "";
            vpnAddress.text = saved.address || "";
            vpnAllowed.text = saved.allowedIps || "";
            uuid = vpn.uuid;
            typing = true;
            open();
            vpnEndpoint.forceActiveFocus();
        }

        // Something typed meanwhile is not written over.
        function reveal(uuid: string, secrets: var): void {
            if (uuid !== addVpnDialog.uuid || !opened) {
                return;
            }
            const show = (field, value) => {
                if (field.text.length === 0) {
                    field.text = value || "";
                }
                field.revealed = true;
            };
            if (openVpn) {
                show(vpnPassword, secrets.password);
            } else {
                show(vpnPrivateKey, secrets.privateKey);
                show(vpnPresharedKey, secrets.presharedKey);
            }
            revealed = true;
            refusal = "";
        }

        // The keys don't stay in the fields once the dialog has gone.
        onClosed: clear()

        text: !typing ? qsTr("Import the file your VPN provider gave you: a WireGuard .conf or an OpenVPN .ovpn file. If you only have the details, type them instead.")
            : !editing ? qsTr("Type the WireGuard details your VPN provider gave you.")
            : morePeers ? qsTr("This VPN has more than one server. The first is shown, and the others stay as they are.")
            : openVpn ? qsTr("Everything else from the provider's file stays as it is.") : ""

        // Side by side while editing, which has more of them.
        GridLayout {
            Layout.fillWidth: true
            visible: addVpnDialog.typing
            columns: addVpnDialog.editing && !addVpnDialog.openVpn ? 2 : 1
            columnSpacing: 12
            rowSpacing: 8

            FormField {
                visible: !addVpnDialog.editing
                label: qsTr("Name")

                UI.TextField {
                    id: vpnName
                    Accessible.name: qsTr("Name")
                    Layout.fillWidth: true
                    placeholderText: qsTr("For example Home office")
                }
            }

            FormField {
                label: qsTr("Server, with its port")

                UI.TextField {
                    id: vpnEndpoint
                    Accessible.name: qsTr("Server, with its port")
                    Layout.fillWidth: true
                    placeholderText: addVpnDialog.openVpn ? "" : qsTr("For example vpn.example.com:51820")
                }
            }

            FormField {
                visible: addVpnDialog.editing && !addVpnDialog.openVpn
                label: qsTr("Allowed addresses")

                UI.TextField {
                    id: vpnAllowed
                    Accessible.name: qsTr("Allowed addresses")
                    Layout.fillWidth: true
                }
            }

            FormField {
                visible: !addVpnDialog.openVpn
                Layout.columnSpan: parent.columns
                label: qsTr("Server's public key")

                UI.TextField {
                    id: vpnPublicKey
                    Accessible.name: qsTr("Server's public key")
                    Layout.fillWidth: true
                }
            }

            FormField {
                visible: !addVpnDialog.openVpn
                Layout.columnSpan: parent.columns
                label: qsTr("Your private key")

                UI.TextField {
                    id: vpnPrivateKey
                    Accessible.name: qsTr("Your private key")
                    Layout.fillWidth: true
                    revealable: true
                    placeholderText: addVpnDialog.editing && !addVpnDialog.revealed ? qsTr("Saved. Leave this empty to keep it") : ""
                }
            }

            FormField {
                visible: addVpnDialog.editing && !addVpnDialog.openVpn
                Layout.columnSpan: parent.columns
                label: qsTr("Preshared key, if your provider gave one")

                UI.TextField {
                    id: vpnPresharedKey
                    Accessible.name: qsTr("Preshared key, if your provider gave one")
                    Layout.fillWidth: true
                    revealable: true
                    placeholderText: addVpnDialog.hasPresharedKey && !addVpnDialog.revealed ? qsTr("Saved. Leave this empty to keep it") : ""
                }
            }

            FormField {
                visible: addVpnDialog.openVpn && addVpnDialog.usesPassword
                label: qsTr("Password")

                UI.TextField {
                    id: vpnPassword
                    Accessible.name: qsTr("Password")
                    Layout.fillWidth: true
                    revealable: true
                    placeholderText: addVpnDialog.revealed ? "" : qsTr("Leave this empty to keep the saved one")
                }
            }

            UI.LinkButton {
                visible: addVpnDialog.editing && !addVpnDialog.revealed && (!addVpnDialog.openVpn || addVpnDialog.usesPassword)
                Layout.columnSpan: parent.columns
                Layout.leftMargin: -4
                text: addVpnDialog.openVpn ? qsTr("Show the saved password") : qsTr("Show the saved keys")
                onClicked: NetworkSettings.revealVpnSecrets(addVpnDialog.uuid)
            }

            FormField {
                visible: !addVpnDialog.openVpn
                label: qsTr("Your address on the VPN")

                UI.TextField {
                    id: vpnAddress
                    Accessible.name: qsTr("Your address on the VPN")
                    Layout.fillWidth: true
                    placeholderText: qsTr("For example 10.64.0.2/32")
                }
            }

            FormField {
                label: addVpnDialog.editing ? qsTr("DNS servers") : qsTr("DNS server, if your provider gave one")

                UI.TextField {
                    id: vpnDns
                    Accessible.name: addVpnDialog.editing ? qsTr("DNS servers") : qsTr("DNS server, if your provider gave one")
                    Layout.fillWidth: true
                    onAccepted: vpnAdd.clicked()
                }
            }
        }

        UI.Label {
            Layout.fillWidth: true
            visible: addVpnDialog.started && text.length > 0
            text: addVpnDialog.problem || addVpnDialog.refusal
            size: 12
            color: UI.Style.danger
            wrapMode: Text.Wrap
            elide: Text.ElideNone
        }

        buttons: [
            UI.Button {
                visible: !addVpnDialog.typing
                text: qsTr("Type the details")
                onClicked: {
                    addVpnDialog.typing = true;
                    vpnName.forceActiveFocus();
                }
            },
            UI.Button {
                visible: !addVpnDialog.typing
                text: qsTr("Import a file")
                kind: "primary"
                onClicked: {
                    addVpnDialog.close();
                    vpnFileDialog.open();
                }
            },
            UI.Button {
                id: vpnAdd
                visible: addVpnDialog.typing
                text: addVpnDialog.editing ? qsTr("Save") : qsTr("Add")
                kind: "primary"
                enabled: addVpnDialog.problem.length === 0 && page.busy.length === 0
                onClicked: {
                    if (!enabled) {
                        return;
                    }
                    if (addVpnDialog.editing) {
                        // Stays open until it is saved, so nothing typed is
                        // lost to a detail that is turned down.
                        addVpnDialog.refusal = "";
                        NetworkSettings.editVpn(addVpnDialog.uuid, addVpnDialog.details);
                        return;
                    }
                    NetworkSettings.addWireGuard(addVpnDialog.details);
                    addVpnDialog.close();
                }
            },
            UI.Button {
                text: qsTr("Cancel")
                onClicked: addVpnDialog.close()
            }
        ]
    }

    FileDialog {
        id: vpnFileDialog
        title: qsTr("Import a VPN")
        nameFilters: [qsTr("WireGuard and OpenVPN files (*.conf *.ovpn)"), qsTr("All files (*)")]
        currentFolder: StandardPaths.writableLocation(StandardPaths.DownloadLocation)
        onAccepted: NetworkSettings.importVpn(selectedFile)
    }

    UI.Dialog {
        id: ipDialog

        readonly property bool manual: ipMode.currentValue === "manual"
        readonly property string problem: manual ? NetworkSettings.checkAddress(ipAddress.text, ipMask.text, ipGateway.text) : ""

        title: qsTr("Edit IP address")
        text: qsTr("Most networks give this computer an address automatically. Set one yourself only if the network needs it.")
        onAboutToShow: {
            ipMode.currentIndex = page.current.manual ? 1 : 0;
            ipAddress.text = page.current.manualAddress || page.current.address || "";
            const prefix = page.current.manualPrefix || page.current.prefix || 24;
            ipMask.text = maskFromPrefix(prefix);
            ipGateway.text = page.current.manualGateway || page.current.gateway || "";
        }

        function maskFromPrefix(prefix) {
            const parts = [];
            for (let i = 0; i < 4; ++i) {
                const bits = Math.max(0, Math.min(8, prefix - i * 8));
                parts.push(256 - Math.pow(2, 8 - bits));
            }
            return parts.join(".");
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 12

            UI.Label {
                Layout.fillWidth: true
                text: qsTr("Set the address")
            }

            UI.ComboBox {
                id: ipMode
                Accessible.name: qsTr("Set the address")
                model: [{ value: "auto", text: qsTr("Automatically") }, { value: "manual", text: qsTr("Myself") }]
            }
        }

        FieldLabel {
            visible: ipDialog.manual
            text: qsTr("IP address")
        }

        UI.TextField {
            id: ipAddress
            Accessible.name: qsTr("IP address")
            Layout.fillWidth: true
            visible: ipDialog.manual
            placeholderText: qsTr("For example 192.168.1.42")
        }

        FieldLabel {
            visible: ipDialog.manual
            text: qsTr("Subnet mask")
        }

        UI.TextField {
            id: ipMask
            Accessible.name: qsTr("Subnet mask")
            Layout.fillWidth: true
            visible: ipDialog.manual
            placeholderText: qsTr("For example 255.255.255.0")
        }

        FieldLabel {
            visible: ipDialog.manual
            text: qsTr("Gateway")
        }

        UI.TextField {
            id: ipGateway
            Accessible.name: qsTr("Gateway")
            Layout.fillWidth: true
            visible: ipDialog.manual
            placeholderText: qsTr("For example 192.168.1.1")
            onAccepted: ipSave.clicked()
        }

        UI.Label {
            Layout.fillWidth: true
            visible: text.length > 0
            text: ipDialog.problem
            size: 12
            color: UI.Style.danger
            wrapMode: Text.Wrap
            elide: Text.ElideNone
        }

        buttons: [
            UI.Button {
                id: ipSave
                text: qsTr("Save")
                kind: "primary"
                enabled: ipDialog.problem.length === 0 && page.busy.length === 0
                onClicked: {
                    if (!enabled) {
                        return;
                    }
                    NetworkSettings.setAddress(!ipDialog.manual, ipAddress.text, ipMask.text, ipGateway.text);
                    ipDialog.close();
                }
            },
            UI.Button {
                text: qsTr("Cancel")
                onClicked: ipDialog.close()
            }
        ]
    }

    component FormField: ColumnLayout {
        property alias label: fieldLabel.text

        Layout.fillWidth: true
        // Two in a row share it equally.
        Layout.preferredWidth: 1
        spacing: 8

        FieldLabel {
            id: fieldLabel
        }
    }

    component FieldLabel: UI.Label {
        Layout.fillWidth: true
        size: 12
        color: UI.Style.inkMuted
    }
}

#pragma once

#include <KConfigWatcher>

#include <QHash>
#include <QObject>
#include <QPointF>
#include <QPointer>
#include <QQmlEngine>
#include <QQuickItem>
#include <QVariantAnimation>

// The taskbar style chosen in Settings > Personalisation: docked along the
// bottom of the screen (the default, as Windows does it) or floating glass
// panels. Settings writes wildosrc [Taskbar] Style; the panel follows the
// change straight away. The same group holds the show desktop sliver at the
// bar's right end (ShowDesktop) and whether hovering it peeks (PeekDesktop),
// the clock and battery choices (ClockSeconds, ClockLongDate,
// BatteryPercent), the input indicator (InputIndicator, on unless turned
// off, and only there with more than one keyboard), the Task view button and the
// line between it and the apps (TaskView, AppsDivider, both on unless turned
// off, as Windows 11 lets Task view be hidden), the built-in corner icons
// (SecurityIcon, UpdatesIcon, PhoneIcon, ArrangeIcon, all on unless turned
// off, as Windows 11 lets its own corner icons be hidden), where Windows
// mode's status sits (WinModePlace, "left" for the bar's left end unless it
// is "clock"), and whether an app's taskbar menu offers End task
// (EndTask, off by default as on Windows 11, where it sits in the developer
// settings: ending an app loses whatever it had unsaved).
//
// Position is the screen edge the taskbar sits on: bottom (the default),
// top, left or right (edge). On the left or right (vertical) it is a narrow
// rail of icons whose width is the size; popupPosition places a menu or
// flyout beside the bar, or above it, level with what was clicked.
//
// The floating bar's measurements are all here, so its pills and every
// button in them agree: how tall and round a pill is, the one gap kept on
// all four sides between a pill and what lights up inside it, and so how
// tall and round a highlight is. They are whole pixels, and the last two
// follow from the rounded others, so the corners stay concentric at every
// size. Buttons use them while spaced is true and their own docked sizes
// otherwise.
class TaskbarStyle : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON
    Q_PROPERTY(bool floating READ floating NOTIFY floatingChanged)
    Q_PROPERTY(bool showDesktop READ showDesktop NOTIFY showDesktopChanged)
    Q_PROPERTY(bool peek READ peek NOTIFY showDesktopChanged)
    Q_PROPERTY(bool clockSeconds READ clockSeconds NOTIFY itemsChanged)
    Q_PROPERTY(bool clockLongDate READ clockLongDate NOTIFY itemsChanged)
    Q_PROPERTY(bool batteryPercent READ batteryPercent NOTIFY itemsChanged)
    Q_PROPERTY(bool inputIndicator READ inputIndicator NOTIFY itemsChanged)
    Q_PROPERTY(bool taskView READ taskView NOTIFY itemsChanged)
    // Search beside Start: "off", "icon" or "box".
    Q_PROPERTY(QString search READ search NOTIFY itemsChanged)
    Q_PROPERTY(bool appsDivider READ appsDivider NOTIFY itemsChanged)
    Q_PROPERTY(bool securityIcon READ securityIcon NOTIFY itemsChanged)
    Q_PROPERTY(bool updatesIcon READ updatesIcon NOTIFY itemsChanged)
    Q_PROPERTY(bool phoneIcon READ phoneIcon NOTIFY itemsChanged)
    Q_PROPERTY(bool arrangeIcon READ arrangeIcon NOTIFY itemsChanged)
    // Windows mode's status: "left", or "clock" for just before the clock.
    Q_PROPERTY(QString winModePlace READ winModePlace NOTIFY itemsChanged)
    Q_PROPERTY(bool separateWindows READ separateWindows NOTIFY itemsChanged)
    Q_PROPERTY(bool windowNames READ windowNames NOTIFY itemsChanged)
    Q_PROPERTY(bool endTask READ endTask NOTIFY endTaskChanged)
    Q_PROPERTY(int size READ size NOTIFY sizeChanged)
    Q_PROPERTY(int shownSize READ shownSize NOTIFY sizeChanged)
    Q_PROPERTY(qreal height READ height NOTIFY heightChanged)
    Q_PROPERTY(qreal scale READ scale NOTIFY heightChanged)
    Q_PROPERTY(bool small READ small NOTIFY heightChanged)
    Q_PROPERTY(bool dragging READ dragging NOTIFY draggingChanged)
    Q_PROPERTY(bool edgeResize READ edgeResize NOTIFY sizeChanged)
    Q_PROPERTY(bool shrinkWhenFull READ shrinkWhenFull NOTIFY sizeChanged)
    Q_PROPERTY(bool spaced READ spaced NOTIFY measuresChanged)
    Q_PROPERTY(int pillHeight READ pillHeight NOTIFY measuresChanged)
    Q_PROPERTY(int pillRadius READ pillRadius NOTIFY measuresChanged)
    Q_PROPERTY(int pillGap READ pillGap NOTIFY measuresChanged)
    Q_PROPERTY(int highlightHeight READ highlightHeight NOTIFY measuresChanged)
    Q_PROPERTY(int highlightRadius READ highlightRadius NOTIFY measuresChanged)
    // Between two highlights side by side, and how much of that a button
    // adds in front of its own on top of the room the panel leaves.
    Q_PROPERTY(int buttonGap READ buttonGap NOTIFY measuresChanged)
    Q_PROPERTY(int buttonLead READ buttonLead NOTIFY measuresChanged)
    // A tray icon's space, and the narrower highlight centred in it.
    Q_PROPERTY(int trayCell READ trayCell NOTIFY measuresChanged)
    Q_PROPERTY(int trayHighlight READ trayHighlight NOTIFY measuresChanged)
    // What Plasma's panel puts between two widgets, which follows the text
    // size and not the bar's. The panel sets it.
    Q_PROPERTY(int widgetSpacing READ widgetSpacing WRITE setWidgetSpacing NOTIFY measuresChanged)
    Q_PROPERTY(QString edge READ edge NOTIFY edgeChanged)
    Q_PROPERTY(bool vertical READ vertical NOTIFY edgeChanged)
    // Settings > Power > Memory is on Save memory. Read once, as the
    // taskbar loads: what it changes is how the taskbar starts.
    Q_PROPERTY(bool saveMemory READ saveMemory CONSTANT)

public:
    explicit TaskbarStyle(QObject *parent = nullptr);
    static TaskbarStyle *create(QQmlEngine *, QJSEngine *);

    static constexpr int Small = 40;
    static constexpr int Standard = 52;
    static constexpr int Large = 64;
    // Dragging the edge picks any whole px from Small up to Largest.
    static constexpr int Largest = 2 * Standard;

    bool saveMemory() const;
    bool floating() const { return m_floating; }
    bool showDesktop() const { return m_showDesktop; }
    bool peek() const { return m_peek; }
    bool clockSeconds() const { return m_clockSeconds; }
    bool clockLongDate() const { return m_clockLongDate; }
    bool batteryPercent() const { return m_batteryPercent; }
    bool inputIndicator() const { return m_inputIndicator; }
    bool taskView() const { return m_taskView; }
    QString search() const { return m_search; }
    bool appsDivider() const { return m_appsDivider; }
    bool securityIcon() const { return m_securityIcon; }
    bool updatesIcon() const { return m_updatesIcon; }
    bool phoneIcon() const { return m_phoneIcon; }
    bool arrangeIcon() const { return m_arrangeIcon; }
    QString winModePlace() const { return m_winModePlace; }
    // A button for every window, instead of one for each app.
    bool separateWindows() const { return m_separateWindows; }
    // The window's name beside its icon, with a button for every window.
    bool windowNames() const { return m_separateWindows && m_windowNames; }
    bool endTask() const { return m_endTask; }
    int size() const { return m_size; }
    int shownSize() const { return m_shown; }
    qreal height() const { return m_height; }
    qreal scale() const { return m_height / Standard; }
    bool small() const { return m_height < 46; }
    bool dragging() const { return m_dragging; }
    bool edgeResize() const { return m_edgeResize; }
    bool shrinkWhenFull() const { return m_shrinkWhenFull; }
    QString edge() const { return m_edge; }
    bool vertical() const { return m_edge == QLatin1String("left") || m_edge == QLatin1String("right"); }

    bool spaced() const { return m_floating; }
    int pillHeight() const;
    int pillRadius() const;
    int pillGap() const;
    int highlightHeight() const { return pillHeight() - 2 * pillGap(); }
    int highlightRadius() const { return pillRadius() - pillGap(); }
    int buttonGap() const;
    int buttonLead() const { return spaced() ? buttonGap() - m_widgetSpacing : 0; }
    int trayCell() const;
    int trayHighlight() const;
    int widgetSpacing() const { return m_widgetSpacing; }
    void setWidgetSpacing(int spacing);

    // Saves the edge; every taskbar moves to it.
    Q_INVOKABLE void setEdge(const QString &edge);
    // Where a popup width by height should go, in item's coordinates, for
    // something at (localX, localY) in item: 12 px above the bar (below it
    // at the top), or 12 px beside it on the left or right, centred on that
    // point along the bar and kept 8 px inside the screen. For popups made
    // as windows of their own (popupType Window) that take x and y relative
    // to their parent item.
    Q_INVOKABLE QPointF popupPosition(QQuickItem *item, qreal width, qreal height, qreal localX, qreal localY) const;

    // Saves the size (one of the three, or what the edge was dragged to)
    // and moves the bar to it.
    Q_INVOKABLE void setSize(int size);
    // The edge drag: the bar follows height, in whole px from Small to
    // Largest, and the height it ends at is saved as the size.
    Q_INVOKABLE void startDrag();
    Q_INVOKABLE void dragTo(qreal height);
    Q_INVOKABLE void endDrag();
    // A click on something that lies over the bar and didn't use it, such as
    // the strip its edge is dragged by: it goes to what is underneath.
    // The point is in over's coordinates.
    Q_INVOKABLE void passClick(QQuickItem *over, qreal x, qreal y, int button, int modifiers) const;
    Q_INVOKABLE QString sizeName(int size) const;
    // Each taskbar's apps say how much room they need, as a share of the
    // room they have, drawn at Standard. With ShrinkWhenFull on, the bar
    // drops a size while any of them would not fit at the chosen one.
    Q_INVOKABLE void reportCrowding(QObject *reporter, qreal needAtStandard);

Q_SIGNALS:
    void floatingChanged();
    void showDesktopChanged();
    void itemsChanged();
    void endTaskChanged();
    void sizeChanged();
    void heightChanged();
    void draggingChanged();
    void edgeChanged();
    void measuresChanged();

private:
    void read();
    void updateShown();
    void moveTo(int size);
    void setHeight(qreal height);

    KConfigWatcher::Ptr m_watcher;
    bool m_floating = false;
    bool m_showDesktop = true;
    bool m_peek = false;
    bool m_clockSeconds = false;
    bool m_clockLongDate = false;
    bool m_batteryPercent = false;
    bool m_inputIndicator = true;
    bool m_taskView = true;
    QString m_search = QStringLiteral("off");
    bool m_appsDivider = true;
    bool m_securityIcon = true;
    bool m_updatesIcon = true;
    bool m_phoneIcon = true;
    bool m_arrangeIcon = true;
    QString m_winModePlace = QStringLiteral("left");
    bool m_separateWindows = false;
    bool m_windowNames = false;
    bool m_endTask = false;
    int m_size = Standard;
    int m_shown = Standard;
    qreal m_height = Standard;
    int m_widgetSpacing = 4;
    bool m_dragging = false;
    bool m_loaded = false;
    bool m_edgeResize = false;
    bool m_shrinkWhenFull = false;
    QString m_edge = QStringLiteral("bottom");
    QVariantAnimation m_motion;
    QHash<QObject *, qreal> m_crowding;
};

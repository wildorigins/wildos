#pragma once

#include <QObject>
#include <QQmlEngine>

// Access keys, as on Windows: a button whose text is "&Save" shows "Save",
// underlines the S while Alt is held and is pressed by Alt+S in its window
// or dialog. Qt Quick's buttons already take Alt+S for such text; this is
// the part they leave out, the drawing.
//
// The rule, chosen so text written without access keys in mind can never
// lose a character: only an "&" followed by a letter or digit marks a key,
// and only the first one does. "&&" is a single "&". Any other "&" ("Sound &
// video") is shown as it is. A text with no "&" is never touched at all.
//
// A button can also be given its key as a letter (Button.accessKey), which
// Dialog does for its buttons, so a translation never has to carry an "&".
class AccessKeys : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    // Alt is held down in this app's active window.
    Q_PROPERTY(bool shown READ shown NOTIFY shownChanged)

public:
    explicit AccessKeys(QObject *parent = nullptr);

    bool shown() const { return m_shown; }

    // The text as it is shown: "&Save" is "Save", "Fish && chips" is "Fish
    // & chips".
    Q_INVOKABLE QString plain(const QString &text) const;
    // Where the access key is in plain(text), or -1 for none.
    Q_INVOKABLE int index(const QString &text) const;
    // plain(text) as StyledText with the access key underlined; `at` is the
    // place in plain(text) to underline when the text marks none itself.
    Q_INVOKABLE QString marked(const QString &text, int at = -1) const;
    // A letter of plain text to use as its access key, the first letter of
    // a word where one is free, else any free letter; -1 if none is.
    // `taken` holds the letters already used, in lower case.
    Q_INVOKABLE int pick(const QString &text, const QString &taken) const;
    // The Enter being pressed went to a text field whose own accepted()
    // does something with it. Qt lets the key carry on to whatever is around
    // the field even so, and a dialog would act on it a second time.
    Q_INVOKABLE bool enterUsed() const { return m_enterUsed; }

Q_SIGNALS:
    void shownChanged();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void setShown(bool shown);

    bool m_shown = false;
    bool m_enterUsed = false;
};

#pragma once

#include <QPointer>
#include <QQuickTextDocument>
#include <QSet>
#include <QSyntaxHighlighter>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>

#include <Sonnet/Speller>

#include <memory>

// Spell checking for the description, as Mail's is for a message: misspelt
// words are marked over the text, never in it. What to check comes from
// Settings > Typing, which keeps it where KDE's Sonnet does
// (~/.config/KDE/Sonnet.conf).
class SpellCheck : public QSyntaxHighlighter
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QQuickTextDocument *document READ quickDocument WRITE setQuickDocument NOTIFY documentChanged)
    // Where the person is typing: the word that ends there isn't finished,
    // so it isn't marked yet.
    Q_PROPERTY(int cursorPosition READ cursorPosition WRITE setCursorPosition NOTIFY cursorPositionChanged)
    // The misspelt words, as [{start, end}], for SpellingMarks to underline.
    Q_PROPERTY(QVariantList marks READ marks NOTIFY marksChanged)

public:
    explicit SpellCheck(QObject *parent = nullptr);
    ~SpellCheck() override;

    QQuickTextDocument *quickDocument() const
    {
        return m_quick;
    }
    void setQuickDocument(QQuickTextDocument *document);
    int cursorPosition() const
    {
        return m_cursor;
    }
    void setCursorPosition(int position);
    QVariantList marks() const;
    // Reads Settings > Typing.
    Q_INVOKABLE void reload();
    // The misspelt word at a place in the text, as {word, start, end,
    // suggestions}; empty when the word there is fine.
    Q_INVOKABLE QVariantMap wordAt(int position) const;
    Q_INVOKABLE void replace(int start, int end, const QString &with);
    // "Add to dictionary": kept with the words Settings > Typing lists.
    Q_INVOKABLE void learn(const QString &word);
    // Left alone until this closes.
    Q_INVOKABLE void ignore(const QString &word);

Q_SIGNALS:
    void documentChanged();
    void cursorPositionChanged();
    void marksChanged();

protected:
    void highlightBlock(const QString &text) override;

private:
    bool wrong(const QString &word) const;
    void recheckAroundCursor();
    void recheckAll();
    void queueMarks();

    QPointer<QQuickTextDocument> m_quick;
    // Made on first use, as it reads a whole dictionary.
    Sonnet::Speller &speller() const;
    mutable std::unique_ptr<Sonnet::Speller> m_speller;
    bool m_marksQueued = false;
    QSet<QString> m_own;
    QSet<QString> m_session;
    bool m_active = false;
    bool m_skipUppercase = false;
    int m_cursor = 0;
    // Where the cursor was at the last recheck, and whether one is queued.
    int m_checkedAt = 0;
    bool m_recheckQueued = false;
    // True while rechecking with the cursor where it has come to rest.
    bool m_cursorSettled = false;
};

#pragma once

#include <QObject>
#include <QPointer>
#include <QStringDecoder>
#include <QStringList>
#include <QTimer>

class TerminalView;
class QWidget;

// When another program opens Terminal to run an install (Steam's setup,
// a driver script: "x-terminal-emulator -e sudo apt install ..."), the run
// goes on the install card too. The output streams to wildos-installs as
// the job's text, an answer typed in the card is typed into the terminal,
// and a question or password prompt the command stops at is reported so
// the card can say it is waiting for you. The window itself behaves as it
// always does.
class InstallRelay : public QObject
{
    Q_OBJECT

public:
    InstallRelay(TerminalView *view, QWidget *window, const QStringList &command);

    // Opened by a program as x-terminal-emulator with an install command,
    // rather than by the person.
    static bool wanted(const QString &argv0, const QStringList &command);
    // The command run inside a small shell that reports its exit status
    // (an escape sequence the terminal does not show) before leaving.
    static QStringList wrap(const QStringList &command);

private Q_SLOTS:
    void onInput(const QString &id, const QString &text);
    void onRaise(const QString &id, const QString &token);

private:
    void onData(const QString &latin1);
    void flush();
    void checkWaiting();
    void report(const QString &state, const QString &note);
    void detach();

    QPointer<TerminalView> m_view;
    QPointer<QWidget> m_window;
    QStringList m_command;
    int m_pid = 0;
    QString m_id;
    bool m_failed = false;
    bool m_detached = false;
    QString m_pending;
    QString m_line;
    QString m_state = QStringLiteral("installing");
    QString m_carry;
    int m_exit = -1;
    QStringDecoder m_decoder{QStringDecoder::Utf8};
    QTimer m_flush;
    QTimer m_quiet;
};

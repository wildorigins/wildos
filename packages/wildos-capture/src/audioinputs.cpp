#include "audioinputs.h"

#include <QCollator>
#include <QProcess>
#include <QRegularExpression>

#include <algorithm>

QVariantList AudioInputs::parseNodes(const QString &text)
{
    static const QRegularExpression field(QStringLiteral("^\\s+([a-z.]+) = \"(.*)\"$"));
    QVariantList found;
    QString id, name, kind;
    int priority = 0;
    const auto keep = [&] {
        if (kind.startsWith(QLatin1String("Audio/Source")) && !id.isEmpty()) {
            found.append(QVariantMap{{QStringLiteral("id"), id}, {QStringLiteral("name"), name.isEmpty() ? id : name},
                                     {QStringLiteral("priority"), priority}});
        }
        id.clear();
        name.clear();
        kind.clear();
        priority = 0;
    };
    const QStringList lines = text.split(QLatin1Char('\n'));
    for (const QString &line : lines) {
        if (line.contains(QLatin1String(", type PipeWire:"))) {
            keep();
            continue;
        }
        const auto match = field.match(line);
        if (!match.hasMatch()) {
            continue;
        }
        const QString key = match.captured(1);
        if (key == QLatin1String("node.name")) {
            id = match.captured(2);
        } else if (key == QLatin1String("node.description")) {
            name = match.captured(2);
        } else if (key == QLatin1String("media.class")) {
            kind = match.captured(2);
        } else if (key == QLatin1String("priority.session")) {
            priority = match.captured(2).toInt();
        }
    }
    keep();
    QCollator order;
    order.setCaseSensitivity(Qt::CaseInsensitive);
    std::stable_sort(found.begin(), found.end(), [&order](const QVariant &a, const QVariant &b) {
        return order.compare(a.toMap().value(QStringLiteral("name")).toString(), b.toMap().value(QStringLiteral("name")).toString()) < 0;
    });
    return found;
}

QString AudioInputs::parseDefault(const QString &text)
{
    static const QRegularExpression value(QStringLiteral("key:'default\\.audio\\.source' value:'\\{\\s*\"name\":\\s*\"([^\"]+)\""));
    return value.match(text).captured(1);
}

void AudioInputs::refresh()
{
    if (m_asking) {
        return;
    }
    m_asking = true;
    auto *nodes = new QProcess(this);
    const auto ended = [this, nodes] {
        nodes->deleteLater();
        const QVariantList list = parseNodes(QString::fromUtf8(nodes->readAllStandardOutput()));
        auto *usual = new QProcess(this);
        const auto known = [this, usual, list] {
            usual->deleteLater();
            m_asking = false;
            take(list, parseDefault(QString::fromUtf8(usual->readAllStandardOutput())));
        };
        connect(usual, &QProcess::finished, this, known);
        connect(usual, &QProcess::errorOccurred, this, [known](QProcess::ProcessError error) {
            if (error == QProcess::FailedToStart) {
                known();
            }
        });
        usual->start(QStringLiteral("pw-metadata"), {QStringLiteral("0"), QStringLiteral("default.audio.source")});
    };
    connect(nodes, &QProcess::finished, this, ended);
    connect(nodes, &QProcess::errorOccurred, this, [ended](QProcess::ProcessError error) {
        if (error == QProcess::FailedToStart) {
            ended();
        }
    });
    nodes->start(QStringLiteral("pw-cli"), {QStringLiteral("ls"), QStringLiteral("Node")});
}

QString AudioInputs::target(const QString &chosen) const
{
    const bool there = std::any_of(m_list.cbegin(), m_list.cend(), [&chosen](const QVariant &entry) {
        return entry.toMap().value(QStringLiteral("id")) == chosen;
    });
    return there || m_instead.isEmpty() ? chosen : m_instead;
}

void AudioInputs::take(const QVariantList &list, const QString &defaultId)
{
    QString usual, best, bestName;
    int highest = -1;
    for (const QVariant &entry : list) {
        const QVariantMap input = entry.toMap();
        if (input.value(QStringLiteral("id")).toString() == defaultId) {
            usual = input.value(QStringLiteral("name")).toString();
        }
        if (const int priority = input.value(QStringLiteral("priority")).toInt(); priority > highest) {
            highest = priority;
            best = input.value(QStringLiteral("id")).toString();
            bestName = input.value(QStringLiteral("name")).toString();
        }
    }
    const QString instead = usual.isEmpty() ? best : QString();
    if (usual.isEmpty()) {
        usual = bestName;
    }
    // An open menu is built again whenever this changes.
    if (list == m_list && usual == m_usual && instead == m_instead) {
        return;
    }
    m_list = list;
    m_usual = usual;
    m_instead = instead;
    Q_EMIT changed();
}

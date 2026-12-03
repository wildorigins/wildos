#pragma once

class QQmlEngine;

// Starting and stopping the widgets inside an engine, shared by
// wildos-edgewidgets on its own and wildos-session's edgewidgets part.
namespace EdgeCore
{
// Takes org.wildos.EdgeWidgets and shows the stacks; false if another
// copy holds the name or the QML fails to load.
__attribute__((visibility("default"))) bool start(QQmlEngine *engine);
__attribute__((visibility("default"))) void stop();
__attribute__((visibility("default"))) bool running();
}

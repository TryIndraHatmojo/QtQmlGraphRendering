#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QtQml>
#include "graphrenderer.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    // Register the GraphRenderer class
    qmlRegisterType<GraphRenderer>("GraphRenderer", 1, 0, "GraphRenderer");

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("CreateGraphQSGGeometryNode", "Main");

    return app.exec();
}

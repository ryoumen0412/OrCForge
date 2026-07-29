#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QFontDatabase>
#include <QDir>
#include <QIcon>
#include "viewmodels/CharacterRosterViewModel.hpp"
#include "viewmodels/CharacterFormViewModel.hpp"

int main(int argc, char* argv[]) {
    QGuiApplication app(argc, argv);
    app.setApplicationName("OrCForge");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("OrCForge Tools");
    app.setDesktopFileName("orcforge");

    // Load fonts from assets/fonts
    QString appDir = QCoreApplication::applicationDirPath();
    QDir fontsDir(appDir + "/assets/fonts");
    if (fontsDir.exists()) {
        for (const auto& fontFile : fontsDir.entryList({"*.ttf", "*.otf"}, QDir::Files)) {
            QFontDatabase::addApplicationFont(fontsDir.filePath(fontFile));
        }
    }

    QQmlApplicationEngine engine;

    qmlRegisterSingletonType(QUrl("qrc:/qml/Theme.qml"), "Theme", 1, 0, "Theme");

    CharacterRosterViewModel rosterModel;
    CharacterFormViewModel formViewModel;

    // Pre-built file:/// URL for asset loading — QUrl is not a JS global in QML,
    // so we construct the URL in C++ and expose it as a plain string.
    QString appDirUrl = QUrl::fromLocalFile(appDir).toString();
    engine.rootContext()->setContextProperty("applicationDirPath", appDir);
    engine.rootContext()->setContextProperty("applicationDirUrl", appDirUrl);
    engine.rootContext()->setContextProperty("rosterModel", &rosterModel);
    engine.rootContext()->setContextProperty("formViewModel", &formViewModel);

    const QUrl url(QStringLiteral("qrc:/qml/main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);

    engine.load(url);

    return app.exec();
}

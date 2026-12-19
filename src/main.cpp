#include "ui/MainWindow.h"
#include "ui/Theme.h"

#include <QApplication>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    QApplication::setOrganizationName(QStringLiteral("ElementLab"));
    QApplication::setApplicationName(QStringLiteral("ElementLab"));
    QApplication::setApplicationDisplayName(QStringLiteral("元素实验室"));
    QApplication::setWindowIcon(Theme::appIcon());
    Theme::loadFonts();
    Theme::applyTheme(app);
    app.setStyleSheet(Theme::styleSheet());
    app.setFont(Theme::font(13));

    MainWindow window;
    window.show();
    return app.exec();
}

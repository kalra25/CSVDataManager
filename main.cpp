#include <QApplication>
#include "window.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);

    Window window;
    window.setWindowTitle("CSV Reader");
    window.resize(200, 400);
    window.show();

    return app.exec();
}

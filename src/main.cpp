#include <QApplication>
#include <QLabel>

// TODO(louis): replace the placeholder label with a MainWindow that owns a
// QThread + FrameSource and shows each frameReady() image (QLabel/QPixmap).
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QLabel w("Camera viewer (scaffold)");
    w.resize(640, 480);
    w.show();
    return app.exec();
}

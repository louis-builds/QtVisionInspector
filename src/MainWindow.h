#pragma once
#include <QMainWindow>

class InspectionController;
class QLabel;
class QPushButton;
class QSlider;

// Shows the controller's state and forwards operator input; no logic of its own.
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(InspectionController &controller, QWidget *parent = nullptr);

private:
    void showFrame(const QImage &image);
    void showState();
    void showCounts();
    void showSensitivity();

    InspectionController &controller_;
    QLabel *video_, *status_, *fps_, *error_, *pass_, *fail_, *sensitivityValue_;
    QPushButton *startStop_, *saveDefault_, *reset_;
    QSlider *sensitivity_;
};

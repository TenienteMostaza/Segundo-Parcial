#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    void readfile();
    void plot();
    void computeEnergy();
private:
    Ui::MainWindow *ui;

    QVector<float> x;
    QVector<float> y;
    QVector<float> tiempo;
    QVector<float> bateria;
    int n = 0;

    void plotx(const QVector<float> &tiempo, const QVector<float> &x, int n);
    void ploty(const QVector<float> &tiempo, const QVector<float> &y, int n);
    void plotb(const QVector<float> &tiempo, const QVector<float> &bateria, int n);
};

#endif // MAINWINDOW_H

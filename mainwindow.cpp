#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <QPen>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    readfile();

    connect(ui->PLOTEO, SIGNAL(clicked()), this, SLOT(plot()));
    connect(ui->compute, SIGNAL(clicked()), this, SLOT(computeEnergy()));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::readfile()
{
    FILE *f = fopen("C:\\Users\\cidni\\Documents\\Info2\\Qt\\Base PARCIAL\\registro_dron.dat", "rb");
    if (!f) return;

    fseek(f, 0, SEEK_END);
    long bytes = ftell(f);
    fseek(f, 0, SEEK_SET);

    n = bytes / (sizeof(float) * 4);

    x.resize(n);
    y.resize(n);
    tiempo.resize(n);
    bateria.resize(n);

    for (int i = 0; i < n; i++) {
        fread(&x[i], sizeof(float), 1, f);
        fread(&y[i], sizeof(float), 1, f);
        fread(&tiempo[i], sizeof(float), 1, f);
        fread(&bateria[i], sizeof(float), 1, f);
    }
    fclose(f);

    bool enTierra = false;
    float ultimaX = x[0];

    for (int i = 0; i < n; i++) {
        if (!enTierra && bateria[i] < 10) {
            enTierra = true;
            ultimaX = x[i];
        }
        if (enTierra) {
            x[i] = ultimaX;
            y[i] = 0;
            if (bateria[i] >= 80) enTierra = false;
        }
    }
}

void MainWindow::plotx(const QVector<float> &tiempo, const QVector<float> &x, int n)
{
    QVector<double> t(n), vx(n);
    for (int i = 0; i < n; i++) {
        t[i] = tiempo[i];
        vx[i] = x[i];
    }
    ui->widget->addGraph();
    ui->widget->graph(0)->setData(t, vx);
    ui->widget->graph(0)->setPen(QPen(Qt::red));
    ui->widget->xAxis->setLabel("Tiempo");
    ui->widget->yAxis->setLabel("X");
    ui->widget->xAxis->setRange(t.first(), t.last());
    ui->widget->yAxis->rescale();
    ui->widget->replot();
}

void MainWindow::ploty(const QVector<float> &tiempo, const QVector<float> &y, int n)
{
    QVector<double> t(n), vy(n);
    for (int i = 0; i < n; i++) {
        t[i] = tiempo[i];
        vy[i] = y[i];
    }
    ui->widget_2->addGraph();
    ui->widget_2->graph(0)->setData(t, vy);
    ui->widget_2->graph(0)->setPen(QPen(Qt::blue));
    ui->widget_2->xAxis->setLabel("Tiempo");
    ui->widget_2->yAxis->setLabel("Y");
    ui->widget_2->xAxis->setRange(t.first(), t.last());
    ui->widget_2->yAxis->rescale();
    ui->widget_2->replot();
}

void MainWindow::plotb(const QVector<float> &tiempo, const QVector<float> &bateria, int n)
{
    QVector<double> t(n), vb(n);
    for (int i = 0; i < n; i++) {
        t[i] = tiempo[i];
        vb[i] = bateria[i];
    }
    ui->widget_3->addGraph();
    ui->widget_3->graph(0)->setData(t, vb);
    ui->widget_3->graph(0)->setPen(QPen(Qt::green));
    ui->widget_3->xAxis->setLabel("Tiempo");
    ui->widget_3->yAxis->setLabel("Batería");
    ui->widget_3->xAxis->setRange(t.first(), t.last());
    ui->widget_3->yAxis->rescale();
    ui->widget_3->replot();
}

void MainWindow::plot()
{
    plotx(tiempo, x, n);
    ploty(tiempo, y, n);
    plotb(tiempo, bateria, n);
}

void MainWindow::computeEnergy()
{
    double tmin = ui->tmin->text().toDouble();
    double tmax = ui->tmax->text().toDouble();

    int iMin = 0, iMax = n-1;
    for (int i = 0; i < n; i++) {
        if (tiempo[i] >= tmin) { iMin = i; break; }
    }
    for (int i = n-1; i >= 0; i--) {
        if (tiempo[i] <= tmax) { iMax = i; break; }
    }

    double area = 0;
    for (int i = iMin; i < iMax; i++) {
        double dt = tiempo[i+1] - tiempo[i];
        double avg = (bateria[i] + bateria[i+1]) / 2.0;
        area += avg * dt;
    }

    ui->energy->setText(QString::number(area));
}



/*
// =========================
// Método de Bisección (simple)
// =========================
double MainWindow::raiz(double a, double b)
{
    double tol = 1e-6;
    int maxIter = 100;

    double fa = f(a);
    double fb = f(b);

    if (fa * fb > 0) {
        qDebug() << "No hay raíz en el intervalo para f1";
        return NAN;
    }

    double c;
    for (int i = 0; i < maxIter; i++) {
        c = (a + b) / 2.0;
        double fc = f(c);

        if (fabs(fc) < tol)
            return c;

        if (fa * fc < 0) {
            b = c;
            fb = fc;
        } else {
            a = c;
            fa = fc;
        }
    }
    return c;
}


void MainWindow::calculoraiz()
{
    // Intervalos independientes
    double a1 = ui->minraiz->text().toDouble();
    double b1 = ui->maxraiz->text().toDouble();

    double root = raiz(a1, b1);

    ui->RAIZ->setText(QString::number(root));
}


// Integración numérica (Trapecio) del área entre dos funciones
double MainWindow::areaBetween(double a, double b, int N)
{
    double h = (b - a) / N;
    double sum = 0.0;

    for (int i = 0; i < N; i++) {
        double x1 = a + i * h;
        double x2 = a + (i+1) * h;

        double y1 = fabs(f1(x1) - f2(x1));
        double y2 = fabs(f1(x2) - f2(x2));

        sum += 0.5 * (y1 + y2) * h;  // trapecio
    }

    return sum;
}

void MainWindow::calcArea()
{
    double a = ui->xminArea->text().toDouble();  // límite inferior ingresado
    double b = ui->xmaxArea->text().toDouble();  // límite superior ingresado
    int N = ui->plot_N->text().toInt();          // número de subdivisiones

    double result = areaBetween(a, b, N);
    qDebug() << "Área entre f1 y f2:" << result;
    ui->resultLabelArea->setText(QString::number(result));
}
*/
/*
// =========================
// Evaluación de función f(x)
// =========================
double MainWindow::f(double x)
{
    try {
        mu::Parser parser;
        parser.DefineVar(L"x", &x);

        // Definir constantes
        parser.DefineConst(L"pi", M_PI);   // π
        parser.DefineConst(L"e", M_E);     // número de Euler

        std::wstring expr = ui->function->text().trimmed().toStdWString();
        parser.SetExpr(expr);
        return parser.Eval();
    }
    catch (mu::Parser::exception_type &e) {
        qDebug() << "Error en la fórmula:" << QString::fromStdWString(e.GetMsg());
        return 0.0;
    }
}
*/

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QSettings>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onLightTheme();
    void onDarkTheme();

private:
    void applyTheme(const QString &theme);
    void loadSettings();
    void saveSettings();

    QTabWidget *m_tabs;
    QString m_currentTheme;
};

#endif // MAINWINDOW_H

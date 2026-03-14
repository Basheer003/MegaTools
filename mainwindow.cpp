#include "mainwindow.h"

#include "tools/textconvertertool.h"
#include "tools/hashingtool.h"
#include "tools/numberbasetool.h"
#include "tools/timestamptool.h"
#include "tools/jsontool.h"
#include "tools/colorconvertertool.h"
#include "tools/regextool.h"
#include "tools/uuidtool.h"
#include "tools/loremipsumtool.h"

#include <QMenuBar>
#include <QStatusBar>
#include <QFile>
#include <QCloseEvent>
#include <QVBoxLayout>
#include <QApplication>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(QString("MegaTools Developer Utilities v%1").arg(APP_VERSION));
    setWindowIcon(QIcon(":/appicon.ico"));
    statusBar()->showMessage(QString("Version: %1").arg(APP_VERSION));
    resize(900, 650);

    // --- Menu Bar ---
    auto *themeMenu = menuBar()->addMenu("Theme");
    themeMenu->addAction("Light Mode", this, &MainWindow::onLightTheme);
    themeMenu->addAction("Dark Mode", this, &MainWindow::onDarkTheme);

    // --- Tab Widget ---
    m_tabs = new QTabWidget;
    m_tabs->setUsesScrollButtons(true);
    m_tabs->setElideMode(Qt::ElideNone);
    m_tabs->addTab(new TextConverterTool, "Text / Base64 / URL");
    m_tabs->addTab(new HashingTool,       "Hashing (MD5, SHA)");
    m_tabs->addTab(new NumberBaseTool,    "Number Base Converter");
    m_tabs->addTab(new TimestampTool,     "Unix Timestamp");
    m_tabs->addTab(new JsonTool,          "JSON Tools");
    m_tabs->addTab(new ColorConverterTool,"Color Converter");
    m_tabs->addTab(new RegexTool,         "Regex Tester");
    m_tabs->addTab(new UuidTool,          "UUID Generator");
    m_tabs->addTab(new LoremIpsumTool,    "Lorem Ipsum");

    auto *central = new QWidget;
    auto *layout = new QVBoxLayout(central);
    layout->setContentsMargins(4, 4, 4, 4);
    layout->addWidget(m_tabs);
    setCentralWidget(central);

    loadSettings();
}

MainWindow::~MainWindow()
{
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    saveSettings();
    event->accept();
}

void MainWindow::loadSettings()
{
    QSettings settings("MegaTools", "MegaTools");
    restoreGeometry(settings.value("window/geometry").toByteArray());
    m_tabs->setCurrentIndex(settings.value("window/activeTab", 0).toInt());
    QString theme = settings.value("theme", "dark").toString();
    applyTheme(theme);
}

void MainWindow::saveSettings()
{
    QSettings settings("MegaTools", "MegaTools");
    settings.setValue("window/geometry", saveGeometry());
    settings.setValue("window/activeTab", m_tabs->currentIndex());
    settings.setValue("theme", m_currentTheme);
}

void MainWindow::onLightTheme()
{
    applyTheme("light");
}

void MainWindow::onDarkTheme()
{
    applyTheme("dark");
}

void MainWindow::applyTheme(const QString &theme)
{
    QString path = ":/" + theme + ".qss";
    QFile file(path);
    if (file.open(QFile::ReadOnly)) {
        qApp->setStyleSheet(file.readAll());
        m_currentTheme = theme;
        file.close();
    }
}

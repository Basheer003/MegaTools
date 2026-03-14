#ifndef REGEXTOOL_H
#define REGEXTOOL_H

#include <QWidget>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QListWidget>
#include <QLabel>

class RegexTool : public QWidget
{
    Q_OBJECT
public:
    explicit RegexTool(QWidget *parent = nullptr);

private slots:
    void onTestRegex();

private:
    QLineEdit *m_pattern;
    QPlainTextEdit *m_testString;
    QListWidget *m_matches;
    QLabel *m_status;
};

#endif // REGEXTOOL_H

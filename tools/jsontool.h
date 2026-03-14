#ifndef JSONTOOL_H
#define JSONTOOL_H

#include <QWidget>
#include <QPlainTextEdit>
#include <QLabel>

class JsonTool : public QWidget
{
    Q_OBJECT
public:
    explicit JsonTool(QWidget *parent = nullptr);

private slots:
    void onFormatJson();

private:
    QPlainTextEdit *m_input;
    QPlainTextEdit *m_output;
    QLabel *m_status;
};

#endif // JSONTOOL_H

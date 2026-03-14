#ifndef TEXTCONVERTERTOOL_H
#define TEXTCONVERTERTOOL_H

#include <QWidget>
#include <QPlainTextEdit>
#include <QPushButton>

class TextConverterTool : public QWidget
{
    Q_OBJECT
public:
    explicit TextConverterTool(QWidget *parent = nullptr);

private slots:
    void onTextToHex();
    void onHexToText();
    void onTextToBase64();
    void onBase64ToText();
    void onUrlEncode();
    void onUrlDecode();

private:
    QPlainTextEdit *m_input;
    QPlainTextEdit *m_output;
};

#endif // TEXTCONVERTERTOOL_H

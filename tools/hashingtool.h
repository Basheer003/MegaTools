#ifndef HASHINGTOOL_H
#define HASHINGTOOL_H

#include <QWidget>
#include <QPlainTextEdit>
#include <QLineEdit>

class HashingTool : public QWidget
{
    Q_OBJECT
public:
    explicit HashingTool(QWidget *parent = nullptr);

private slots:
    void onInputChanged();

private:
    QPlainTextEdit *m_input;
    QLineEdit *m_md5;
    QLineEdit *m_sha1;
    QLineEdit *m_sha256;
    QLineEdit *m_sha512;
};

#endif // HASHINGTOOL_H

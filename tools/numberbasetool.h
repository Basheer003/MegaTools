#ifndef NUMBERBASETOOL_H
#define NUMBERBASETOOL_H

#include <QWidget>
#include <QLineEdit>

class NumberBaseTool : public QWidget
{
    Q_OBJECT
public:
    explicit NumberBaseTool(QWidget *parent = nullptr);

private slots:
    void onDecChanged(const QString &text);
    void onHexChanged(const QString &text);
    void onBinChanged(const QString &text);
    void onOctChanged(const QString &text);

private:
    void updateBases(qint64 value, QObject *sender);

    QLineEdit *m_dec;
    QLineEdit *m_hex;
    QLineEdit *m_bin;
    QLineEdit *m_oct;
    bool m_updating = false;
};

#endif // NUMBERBASETOOL_H

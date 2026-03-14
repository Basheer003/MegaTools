#ifndef COLORCONVERTERTOOL_H
#define COLORCONVERTERTOOL_H

#include <QWidget>
#include <QLineEdit>
#include <QFrame>

class ColorConverterTool : public QWidget
{
    Q_OBJECT
public:
    explicit ColorConverterTool(QWidget *parent = nullptr);

private slots:
    void onHexChanged(const QString &text);
    void onRgbChanged();
    void onHslChanged();
    void onPickColor();

private:
    void updateFields(const QColor &color, QObject *sender);

    QLineEdit *m_hex;
    QLineEdit *m_red;
    QLineEdit *m_green;
    QLineEdit *m_blue;
    QLineEdit *m_hue;
    QLineEdit *m_sat;
    QLineEdit *m_light;
    QFrame *m_preview;
    bool m_updating = false;
};

#endif // COLORCONVERTERTOOL_H

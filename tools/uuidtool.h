#ifndef UUIDTOOL_H
#define UUIDTOOL_H

#include <QWidget>
#include <QLineEdit>

class UuidTool : public QWidget
{
    Q_OBJECT
public:
    explicit UuidTool(QWidget *parent = nullptr);

private slots:
    void onGenerate();
    void onCopy();

private:
    QLineEdit *m_uuid;
};

#endif // UUIDTOOL_H

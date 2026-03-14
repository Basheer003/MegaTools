#ifndef TIMESTAMPTOOL_H
#define TIMESTAMPTOOL_H

#include <QWidget>
#include <QLineEdit>
#include <QDateTimeEdit>

class TimestampTool : public QWidget
{
    Q_OBJECT
public:
    explicit TimestampTool(QWidget *parent = nullptr);

private slots:
    void onTimestampToDate();
    void onDateToTimestamp();
    void onNow();

private:
    QLineEdit *m_timestamp;
    QDateTimeEdit *m_dateTime;
};

#endif // TIMESTAMPTOOL_H

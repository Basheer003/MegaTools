#include "timestamptool.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QPushButton>
#include <QDateTime>
#include <QMessageBox>

TimestampTool::TimestampTool(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    auto *form = new QFormLayout;

    m_timestamp = new QLineEdit;
    m_timestamp->setFont(QFont("Consolas", 10));
    form->addRow("<b>Unix Timestamp (seconds)</b>", m_timestamp);

    auto *btnLayout = new QHBoxLayout;
    auto *btnToDate = new QPushButton(QString::fromUtf8("▼   Convert to Date   ▼"));
    auto *btnToTimestamp = new QPushButton(QString::fromUtf8("▲ Convert to Timestamp ▲"));
    auto *btnNow = new QPushButton("Now");
    btnLayout->addWidget(btnToDate);
    btnLayout->addWidget(btnToTimestamp);
    btnLayout->addStretch();
    btnLayout->addWidget(btnNow);
    form->addRow("", btnLayout);

    m_dateTime = new QDateTimeEdit;
    m_dateTime->setFont(QFont("Consolas", 10));
    m_dateTime->setDisplayFormat("yyyy-MM-dd hh:mm:ss");
    m_dateTime->setCalendarPopup(true);
    form->addRow("<b>Human-Readable Date (UTC)</b>", m_dateTime);

    layout->addLayout(form);
    layout->addStretch();

    connect(btnToDate, &QPushButton::clicked, this, &TimestampTool::onTimestampToDate);
    connect(btnToTimestamp, &QPushButton::clicked, this, &TimestampTool::onDateToTimestamp);
    connect(btnNow, &QPushButton::clicked, this, &TimestampTool::onNow);

    onNow();
}

void TimestampTool::onTimestampToDate()
{
    bool ok;
    qint64 ts = m_timestamp->text().toLongLong(&ok);
    if (ok) {
        m_dateTime->setDateTime(QDateTime::fromSecsSinceEpoch(ts, Qt::UTC));
    } else {
        QMessageBox::warning(this, "Invalid Input", "Please enter a valid Unix timestamp (integer).");
    }
}

void TimestampTool::onDateToTimestamp()
{
    qint64 ts = m_dateTime->dateTime().toSecsSinceEpoch();
    m_timestamp->setText(QString::number(ts));
}

void TimestampTool::onNow()
{
    qint64 now = QDateTime::currentSecsSinceEpoch();
    m_timestamp->setText(QString::number(now));
    onTimestampToDate();
}

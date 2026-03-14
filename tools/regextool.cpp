#include "regextool.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QRegularExpression>

RegexTool::RegexTool(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);

    layout->addWidget(new QLabel("<b>Regular Expression</b>"));
    m_pattern = new QLineEdit;
    m_pattern->setFont(QFont("Consolas"));
    m_pattern->setPlaceholderText("Enter your regex pattern here...");
    layout->addWidget(m_pattern);

    layout->addWidget(new QLabel("<b>Test String</b>"));
    m_testString = new QPlainTextEdit;
    m_testString->setFont(QFont("Consolas"));
    layout->addWidget(m_testString);

    m_status = new QLabel("Status: Enter a regular expression.");
    layout->addWidget(m_status);

    layout->addWidget(new QLabel("<b>Matches</b>"));
    m_matches = new QListWidget;
    layout->addWidget(m_matches);

    connect(m_pattern, &QLineEdit::textChanged, this, &RegexTool::onTestRegex);
    connect(m_testString, &QPlainTextEdit::textChanged, this, &RegexTool::onTestRegex);
}

void RegexTool::onTestRegex()
{
    m_matches->clear();
    QString pattern = m_pattern->text();
    QString testString = m_testString->toPlainText();

    if (pattern.isEmpty()) {
        m_status->setText("Status: Enter a regular expression.");
        return;
    }

    QRegularExpression regex(pattern);
    if (!regex.isValid()) {
        m_status->setText(QString("Status: <span style='color:red;'>Invalid Pattern</span> - %1").arg(regex.errorString()));
        return;
    }

    QRegularExpressionMatchIterator i = regex.globalMatch(testString);
    int count = 0;
    while (i.hasNext()) {
        QRegularExpressionMatch match = i.next();
        new QListWidgetItem(
            QString("Match %1: '%2' at position %3").arg(count + 1).arg(match.captured(0)).arg(match.capturedStart()),
            m_matches);
        count++;
    }

    m_status->setText(QString("Status: <span style='color:green;'>Found %1 matches.</span>").arg(count));
}

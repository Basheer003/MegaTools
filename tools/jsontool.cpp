#include "jsontool.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSplitter>
#include <QJsonDocument>
#include <QJsonParseError>

JsonTool::JsonTool(QWidget *parent)
    : QWidget(parent)
{
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(4, 4, 4, 4);
    mainLayout->setSpacing(4);

    // Button bar at top (fixed height)
    auto *btnLayout = new QHBoxLayout;
    auto *btnFormat = new QPushButton("Format && Validate");
    m_status = new QLabel("Status: Awaiting input...");
    btnLayout->addWidget(btnFormat);
    btnLayout->addWidget(m_status);
    btnLayout->addStretch();
    mainLayout->addLayout(btnLayout);

    // Side-by-side splitter (fills remaining space)
    auto *splitter = new QSplitter(Qt::Horizontal);

    // Left: input
    auto *inputContainer = new QWidget;
    auto *inputLayout = new QVBoxLayout(inputContainer);
    inputLayout->setContentsMargins(0, 0, 0, 0);
    inputLayout->setSpacing(2);
    inputLayout->addWidget(new QLabel("<b>JSON Input</b>"));
    m_input = new QPlainTextEdit;
    m_input->setFont(QFont("Consolas", 10));
    inputLayout->addWidget(m_input, 1);

    // Right: output
    auto *outputContainer = new QWidget;
    auto *outputLayout = new QVBoxLayout(outputContainer);
    outputLayout->setContentsMargins(0, 0, 0, 0);
    outputLayout->setSpacing(2);
    outputLayout->addWidget(new QLabel("<b>Formatted Output</b>"));
    m_output = new QPlainTextEdit;
    m_output->setFont(QFont("Consolas", 10));
    m_output->setReadOnly(true);
    outputLayout->addWidget(m_output, 1);

    splitter->addWidget(inputContainer);
    splitter->addWidget(outputContainer);
    splitter->setStretchFactor(0, 1);
    splitter->setStretchFactor(1, 1);
    splitter->setChildrenCollapsible(false);

    mainLayout->addWidget(splitter, 1);

    connect(btnFormat, &QPushButton::clicked, this, &JsonTool::onFormatJson);
}

void JsonTool::onFormatJson()
{
    QString rawJson = m_input->toPlainText();
    if (rawJson.trimmed().isEmpty()) {
        m_status->setText("Status: Input is empty.");
        return;
    }

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(rawJson.toUtf8(), &parseError);

    if (parseError.error != QJsonParseError::NoError) {
        m_status->setText(QString("Status: <span style='color:red;'>Invalid JSON</span> - %1 at offset %2")
                          .arg(parseError.errorString())
                          .arg(parseError.offset));
        m_output->clear();
    } else {
        m_status->setText("Status: <span style='color:green;'>Valid JSON</span>");
        m_output->setPlainText(doc.toJson(QJsonDocument::Indented));
    }
}

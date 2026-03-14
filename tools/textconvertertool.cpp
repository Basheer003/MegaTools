#include "textconvertertool.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QUrl>

TextConverterTool::TextConverterTool(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);

    layout->addWidget(new QLabel("<b>Input</b>"));

    m_input = new QPlainTextEdit;
    m_input->setFont(QFont("Consolas", 10));
    layout->addWidget(m_input);

    auto *btnLayout = new QHBoxLayout;
    auto *btnTextToHex = new QPushButton("Text → Hex");
    auto *btnHexToText = new QPushButton("Hex → Text");
    auto *btnTextToBase64 = new QPushButton("Text → Base64");
    auto *btnBase64ToText = new QPushButton("Base64 → Text");
    auto *btnUrlEncode = new QPushButton("URL Encode");
    auto *btnUrlDecode = new QPushButton("URL Decode");
    btnLayout->addWidget(btnTextToHex);
    btnLayout->addWidget(btnHexToText);
    btnLayout->addWidget(btnTextToBase64);
    btnLayout->addWidget(btnBase64ToText);
    btnLayout->addWidget(btnUrlEncode);
    btnLayout->addWidget(btnUrlDecode);
    layout->addLayout(btnLayout);

    layout->addWidget(new QLabel("<b>Output</b>"));

    m_output = new QPlainTextEdit;
    m_output->setFont(QFont("Consolas", 10));
    m_output->setReadOnly(true);
    layout->addWidget(m_output);

    connect(btnTextToHex, &QPushButton::clicked, this, &TextConverterTool::onTextToHex);
    connect(btnHexToText, &QPushButton::clicked, this, &TextConverterTool::onHexToText);
    connect(btnTextToBase64, &QPushButton::clicked, this, &TextConverterTool::onTextToBase64);
    connect(btnBase64ToText, &QPushButton::clicked, this, &TextConverterTool::onBase64ToText);
    connect(btnUrlEncode, &QPushButton::clicked, this, &TextConverterTool::onUrlEncode);
    connect(btnUrlDecode, &QPushButton::clicked, this, &TextConverterTool::onUrlDecode);
}

void TextConverterTool::onTextToHex()
{
    QString input = m_input->toPlainText();
    QByteArray hex = input.toUtf8().toHex(' ');
    m_output->setPlainText(hex.toUpper());
}

void TextConverterTool::onHexToText()
{
    QString input = m_input->toPlainText().remove(QChar(' ')).remove(QChar('\n'));
    QByteArray hex = QByteArray::fromHex(input.toLatin1());
    m_output->setPlainText(QString::fromUtf8(hex));
}

void TextConverterTool::onTextToBase64()
{
    QString input = m_input->toPlainText();
    QByteArray base64 = input.toUtf8().toBase64();
    m_output->setPlainText(base64);
}

void TextConverterTool::onBase64ToText()
{
    QString input = m_input->toPlainText();
    QByteArray text = QByteArray::fromBase64(input.toLatin1());
    m_output->setPlainText(text);
}

void TextConverterTool::onUrlEncode()
{
    QString input = m_input->toPlainText();
    QByteArray encoded = QUrl::toPercentEncoding(input);
    m_output->setPlainText(encoded);
}

void TextConverterTool::onUrlDecode()
{
    QString input = m_input->toPlainText();
    QString decoded = QUrl::fromPercentEncoding(input.toLatin1());
    m_output->setPlainText(decoded);
}

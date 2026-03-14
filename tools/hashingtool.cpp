#include "hashingtool.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QCryptographicHash>

HashingTool::HashingTool(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);

    layout->addWidget(new QLabel("<b>Input Text</b> (Hashes update automatically as you type)"));

    m_input = new QPlainTextEdit;
    layout->addWidget(m_input);

    auto *form = new QFormLayout;
    m_md5 = new QLineEdit;
    m_md5->setReadOnly(true);
    m_md5->setFont(QFont("Consolas"));
    m_sha1 = new QLineEdit;
    m_sha1->setReadOnly(true);
    m_sha1->setFont(QFont("Consolas"));
    m_sha256 = new QLineEdit;
    m_sha256->setReadOnly(true);
    m_sha256->setFont(QFont("Consolas"));
    m_sha512 = new QLineEdit;
    m_sha512->setReadOnly(true);
    m_sha512->setFont(QFont("Consolas"));

    form->addRow("<b>MD5:</b>", m_md5);
    form->addRow("<b>SHA-1:</b>", m_sha1);
    form->addRow("<b>SHA-256:</b>", m_sha256);
    form->addRow("<b>SHA-512:</b>", m_sha512);
    layout->addLayout(form);
    layout->addStretch();

    connect(m_input, &QPlainTextEdit::textChanged, this, &HashingTool::onInputChanged);
}

void HashingTool::onInputChanged()
{
    QByteArray data = m_input->toPlainText().toUtf8();
    m_md5->setText(QCryptographicHash::hash(data, QCryptographicHash::Md5).toHex());
    m_sha1->setText(QCryptographicHash::hash(data, QCryptographicHash::Sha1).toHex());
    m_sha256->setText(QCryptographicHash::hash(data, QCryptographicHash::Sha256).toHex());
    m_sha512->setText(QCryptographicHash::hash(data, QCryptographicHash::Sha512).toHex());
}

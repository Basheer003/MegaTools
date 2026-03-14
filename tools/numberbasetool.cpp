#include "numberbasetool.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QRegularExpressionValidator>

NumberBaseTool::NumberBaseTool(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("Enter a value in any field and the others will update automatically."));

    auto *form = new QFormLayout;

    m_dec = new QLineEdit;
    m_dec->setFont(QFont("Consolas", 10));
    m_dec->setValidator(new QRegularExpressionValidator(QRegularExpression("[0-9]+"), this));

    m_hex = new QLineEdit;
    m_hex->setFont(QFont("Consolas", 10));
    m_hex->setValidator(new QRegularExpressionValidator(QRegularExpression("[0-9A-Fa-f]+"), this));

    m_bin = new QLineEdit;
    m_bin->setFont(QFont("Consolas", 10));
    m_bin->setValidator(new QRegularExpressionValidator(QRegularExpression("[0-1]+"), this));

    m_oct = new QLineEdit;
    m_oct->setFont(QFont("Consolas", 10));
    m_oct->setValidator(new QRegularExpressionValidator(QRegularExpression("[0-7]+"), this));

    form->addRow("<b>Decimal</b>", m_dec);
    form->addRow("<b>Hexadecimal</b>", m_hex);
    form->addRow("<b>Binary</b>", m_bin);
    form->addRow("<b>Octal</b>", m_oct);
    layout->addLayout(form);
    layout->addStretch();

    connect(m_dec, &QLineEdit::textChanged, this, &NumberBaseTool::onDecChanged);
    connect(m_hex, &QLineEdit::textChanged, this, &NumberBaseTool::onHexChanged);
    connect(m_bin, &QLineEdit::textChanged, this, &NumberBaseTool::onBinChanged);
    connect(m_oct, &QLineEdit::textChanged, this, &NumberBaseTool::onOctChanged);
}

void NumberBaseTool::updateBases(qint64 value, QObject *sender)
{
    if (m_updating) return;
    m_updating = true;

    if (sender != m_dec) m_dec->setText(QString::number(value));
    if (sender != m_hex) m_hex->setText(QString::number(value, 16).toUpper());
    if (sender != m_bin) m_bin->setText(QString::number(value, 2));
    if (sender != m_oct) m_oct->setText(QString::number(value, 8));

    m_updating = false;
}

void NumberBaseTool::onDecChanged(const QString &text) { bool ok; qint64 v = text.toLongLong(&ok); if (ok) updateBases(v, m_dec); }
void NumberBaseTool::onHexChanged(const QString &text) { bool ok; qint64 v = text.toLongLong(&ok, 16); if (ok) updateBases(v, m_hex); }
void NumberBaseTool::onBinChanged(const QString &text) { bool ok; qint64 v = text.toLongLong(&ok, 2); if (ok) updateBases(v, m_bin); }
void NumberBaseTool::onOctChanged(const QString &text) { bool ok; qint64 v = text.toLongLong(&ok, 8); if (ok) updateBases(v, m_oct); }

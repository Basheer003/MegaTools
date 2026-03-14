#include "colorconvertertool.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QPushButton>
#include <QColorDialog>
#include <QColor>
#include <QIntValidator>
#include <QRegularExpressionValidator>

ColorConverterTool::ColorConverterTool(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    auto *hLayout = new QHBoxLayout;

    auto *form = new QFormLayout;

    m_hex = new QLineEdit;
    m_hex->setValidator(new QRegularExpressionValidator(QRegularExpression("#?[0-9A-Fa-f]{6}"), this));
    m_hex->setPlaceholderText("#RRGGBB");
    form->addRow("<b>HEX</b>", m_hex);

    auto *rgbLayout = new QHBoxLayout;
    m_red = new QLineEdit;
    m_red->setPlaceholderText("R");
    m_red->setValidator(new QIntValidator(0, 255, this));
    m_green = new QLineEdit;
    m_green->setPlaceholderText("G");
    m_green->setValidator(new QIntValidator(0, 255, this));
    m_blue = new QLineEdit;
    m_blue->setPlaceholderText("B");
    m_blue->setValidator(new QIntValidator(0, 255, this));
    rgbLayout->addWidget(m_red);
    rgbLayout->addWidget(m_green);
    rgbLayout->addWidget(m_blue);
    form->addRow("<b>RGB</b>", rgbLayout);

    auto *hslLayout = new QHBoxLayout;
    m_hue = new QLineEdit;
    m_hue->setPlaceholderText("H");
    m_hue->setValidator(new QIntValidator(0, 359, this));
    m_sat = new QLineEdit;
    m_sat->setPlaceholderText("S");
    m_sat->setValidator(new QIntValidator(0, 255, this));
    m_light = new QLineEdit;
    m_light->setPlaceholderText("L");
    m_light->setValidator(new QIntValidator(0, 255, this));
    hslLayout->addWidget(m_hue);
    hslLayout->addWidget(m_sat);
    hslLayout->addWidget(m_light);
    form->addRow("<b>HSL</b>", hslLayout);

    hLayout->addLayout(form);

    auto *previewLayout = new QVBoxLayout;
    m_preview = new QFrame;
    m_preview->setMinimumSize(150, 150);
    m_preview->setFrameShape(QFrame::StyledPanel);
    previewLayout->addWidget(m_preview);
    auto *btnPick = new QPushButton("Pick Color...");
    previewLayout->addWidget(btnPick);
    hLayout->addLayout(previewLayout);

    layout->addLayout(hLayout);
    layout->addStretch();

    connect(m_hex, &QLineEdit::textChanged, this, &ColorConverterTool::onHexChanged);
    connect(m_red, &QLineEdit::textChanged, this, [this](const QString &){ onRgbChanged(); });
    connect(m_green, &QLineEdit::textChanged, this, [this](const QString &){ onRgbChanged(); });
    connect(m_blue, &QLineEdit::textChanged, this, [this](const QString &){ onRgbChanged(); });
    connect(m_hue, &QLineEdit::textChanged, this, [this](const QString &){ onHslChanged(); });
    connect(m_sat, &QLineEdit::textChanged, this, [this](const QString &){ onHslChanged(); });
    connect(m_light, &QLineEdit::textChanged, this, [this](const QString &){ onHslChanged(); });
    connect(btnPick, &QPushButton::clicked, this, &ColorConverterTool::onPickColor);

    updateFields(QColor(Qt::blue), nullptr);
}

void ColorConverterTool::updateFields(const QColor &color, QObject *sender)
{
    if (m_updating || !color.isValid()) return;
    m_updating = true;

    if (sender != m_hex)
        m_hex->setText(color.name().toUpper());

    if (sender != m_red && sender != m_green && sender != m_blue) {
        m_red->setText(QString::number(color.red()));
        m_green->setText(QString::number(color.green()));
        m_blue->setText(QString::number(color.blue()));
    }

    if (sender != m_hue && sender != m_sat && sender != m_light) {
        m_hue->setText(QString::number(color.hslHue() == -1 ? 0 : color.hslHue()));
        m_sat->setText(QString::number(color.hslSaturation()));
        m_light->setText(QString::number(color.lightness()));
    }

    m_preview->setStyleSheet(QString("background-color: %1; border: 1px solid #888;").arg(color.name()));

    m_updating = false;
}

void ColorConverterTool::onHexChanged(const QString &text)
{
    QString clean = text;
    if (!clean.startsWith("#")) clean = "#" + clean;
    QColor color(clean);
    if (color.isValid()) updateFields(color, m_hex);
}

void ColorConverterTool::onRgbChanged()
{
    QColor color(m_red->text().toInt(), m_green->text().toInt(), m_blue->text().toInt());
    if (color.isValid()) updateFields(color, m_red);
}

void ColorConverterTool::onHslChanged()
{
    QColor color;
    color.setHsl(m_hue->text().toInt(), m_sat->text().toInt(), m_light->text().toInt());
    if (color.isValid()) updateFields(color, m_hue);
}

void ColorConverterTool::onPickColor()
{
    QColor color = QColorDialog::getColor(Qt::white, this, "Select Color");
    if (color.isValid()) updateFields(color, nullptr);
}

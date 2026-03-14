#include "uuidtool.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QToolButton>
#include <QUuid>
#include <QClipboard>
#include <QApplication>
#include <QStyle>

UuidTool::UuidTool(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);

    layout->addWidget(new QLabel("<b>Generated UUID (v4)</b>"));

    auto *row = new QHBoxLayout;
    m_uuid = new QLineEdit;
    m_uuid->setFont(QFont("Consolas", 12));
    m_uuid->setReadOnly(true);
    row->addWidget(m_uuid);

    auto *btnCopy = new QToolButton;
    btnCopy->setIcon(style()->standardIcon(QStyle::SP_DialogSaveButton));
    btnCopy->setToolTip("Copy to clipboard");
    row->addWidget(btnCopy);
    layout->addLayout(row);

    auto *btnGenerate = new QPushButton("Generate New UUID");
    layout->addWidget(btnGenerate);
    layout->addStretch();

    connect(btnGenerate, &QPushButton::clicked, this, &UuidTool::onGenerate);
    connect(btnCopy, &QToolButton::clicked, this, &UuidTool::onCopy);

    onGenerate();
}

void UuidTool::onGenerate()
{
    m_uuid->setText(QUuid::createUuid().toString(QUuid::WithoutBraces));
}

void UuidTool::onCopy()
{
    QApplication::clipboard()->setText(m_uuid->text());
}

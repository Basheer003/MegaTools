#include "loremipsumtool.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QRandomGenerator>

LoremIpsumTool::LoremIpsumTool(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);

    auto *row = new QHBoxLayout;
    row->addWidget(new QLabel("Generate"));
    m_count = new QSpinBox;
    m_count->setRange(1, 999);
    m_count->setValue(5);
    row->addWidget(m_count);

    m_wordsRadio = new QRadioButton("Words");
    m_sentencesRadio = new QRadioButton("Sentences");
    m_paragraphsRadio = new QRadioButton("Paragraphs");
    m_paragraphsRadio->setChecked(true);
    row->addWidget(m_wordsRadio);
    row->addWidget(m_sentencesRadio);
    row->addWidget(m_paragraphsRadio);

    auto *btnGenerate = new QPushButton("Generate Text");
    row->addWidget(btnGenerate);
    row->addStretch();
    layout->addLayout(row);

    m_output = new QPlainTextEdit;
    m_output->setReadOnly(true);
    layout->addWidget(m_output);

    connect(btnGenerate, &QPushButton::clicked, this, &LoremIpsumTool::onGenerate);
}

void LoremIpsumTool::onGenerate()
{
    static const QStringList dictionary = {
        "lorem", "ipsum", "dolor", "sit", "amet", "consectetur", "adipiscing", "elit",
        "sed", "do", "eiusmod", "tempor", "incididunt", "ut", "labore", "et", "dolore",
        "magna", "aliqua", "enim", "ad", "minim", "veniam", "quis", "nostrud",
        "exercitation", "ullamco", "laboris", "nisi", "aliquip", "ex", "ea", "commodo",
        "consequat", "duis", "aute", "irure", "in", "reprehenderit", "voluptate",
        "velit", "esse", "cillum", "eu", "fugiat", "nulla", "pariatur", "excepturi",
        "sint", "occaecat", "cupidatat", "non", "proident", "sunt", "culpa", "qui",
        "officia", "deserunt", "mollit", "anim", "id", "est", "laborum"
    };

    auto *rng = QRandomGenerator::global();
    int count = m_count->value();
    QString result;

    auto randomWord = [&]() { return dictionary[rng->bounded(dictionary.size())]; };

    if (m_wordsRadio->isChecked()) {
        for (int i = 0; i < count; ++i) {
            result += randomWord() + " ";
        }
    } else if (m_sentencesRadio->isChecked()) {
        for (int i = 0; i < count; ++i) {
            int len = 5 + rng->bounded(16);
            QString sentence;
            for (int j = 0; j < len; ++j)
                sentence += randomWord() + " ";
            sentence = sentence.trimmed();
            sentence[0] = sentence[0].toUpper();
            result += sentence + ". ";
        }
    } else {
        for (int i = 0; i < count; ++i) {
            int pLen = 3 + rng->bounded(6);
            for (int j = 0; j < pLen; ++j) {
                int sLen = 5 + rng->bounded(16);
                QString sentence;
                for (int k = 0; k < sLen; ++k)
                    sentence += randomWord() + " ";
                sentence = sentence.trimmed();
                sentence[0] = sentence[0].toUpper();
                result += sentence + ". ";
            }
            result += "\n\n";
        }
    }
    m_output->setPlainText(result.trimmed());
}

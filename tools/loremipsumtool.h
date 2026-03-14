#ifndef LOREMIPSUMTOOL_H
#define LOREMIPSUMTOOL_H

#include <QWidget>
#include <QSpinBox>
#include <QRadioButton>
#include <QPlainTextEdit>

class LoremIpsumTool : public QWidget
{
    Q_OBJECT
public:
    explicit LoremIpsumTool(QWidget *parent = nullptr);

private slots:
    void onGenerate();

private:
    QSpinBox *m_count;
    QRadioButton *m_wordsRadio;
    QRadioButton *m_sentencesRadio;
    QRadioButton *m_paragraphsRadio;
    QPlainTextEdit *m_output;
};

#endif // LOREMIPSUMTOOL_H

// MainWindow.h  -  the window the user sees (Qt)     [Member 5, each slot: its feature's member]
//
// Top to bottom: email box, 3 buttons, result, why, search the Trie.
// The window has NO tree code: it reads a box, calls SpamFilter, shows the answer.
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QLabel>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QListWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "SpamFilter.h"

class MainWindow : public QWidget
{
private:
    SpamFilter filter;

    QTextEdit*   emailBox    = new QTextEdit();
    QLabel*      resultLabel = new QLabel("Write an email and press Check");
    QListWidget* reasonsList = new QListWidget();
    QLineEdit*   searchBox   = new QLineEdit();
    QListWidget* wordsList   = new QListWidget();

public:
    // [Member 5]  Build the window
    MainWindow()
    {
        setWindowTitle("Email Spam Filter - Trie");
        resize(700, 750);

        // ---------- the buttons ----------
        QPushButton* checkButton = new QPushButton("Check");
        QPushButton* spamButton  = new QPushButton("Teach: Spam");
        QPushButton* hamButton   = new QPushButton("Teach: Not Spam");

        QHBoxLayout* buttons = new QHBoxLayout();
        buttons->addWidget(checkButton);
        buttons->addWidget(spamButton);
        buttons->addWidget(hamButton);

        // ---------- everything top to bottom ----------
        QVBoxLayout* page = new QVBoxLayout(this);
        page->addWidget(new QLabel("Email:"));
        page->addWidget(emailBox);
        page->addLayout(buttons);
        page->addWidget(resultLabel);
        page->addWidget(new QLabel("Why? Each word's vote:"));
        page->addWidget(reasonsList);
        page->addWidget(new QLabel("Search the Trie (type the start of a word):"));
        page->addWidget(searchBox);
        page->addWidget(wordsList);

        resultLabel->setAlignment(Qt::AlignCenter);
        resultLabel->setStyleSheet("font-size: 20px; font-weight: bold;");

        // ---------- what happens when you click or type ----------
        connect(checkButton, &QPushButton::clicked,   this, &MainWindow::checkEmail);
        connect(spamButton,  &QPushButton::clicked,   this, &MainWindow::teachSpam);
        connect(hamButton,   &QPushButton::clicked,   this, &MainWindow::teachNotSpam);
        connect(searchBox,   &QLineEdit::textChanged, this, &MainWindow::searchWords);

        // ---------- start ----------
        filter.learnFromFile("train.txt");
        searchWords();
    }

private:
    // [Member 2]  Button "Check": show the result on screen
    void checkEmail()
    {
        CheckResult result = filter.check(emailBox->toPlainText().toStdString());
        QString percent = QString::number(result.spamPercent) + "% spam";

        if (result.isSpam)
        {
            resultLabel->setText("SPAM   (" + percent + ")");
            resultLabel->setStyleSheet("font-size: 20px; font-weight: bold; color: white; background-color: #c62828;");
        }
        else
        {
            resultLabel->setText("NOT SPAM   (" + percent + ")");
            resultLabel->setStyleSheet("font-size: 20px; font-weight: bold; color: white; background-color: #2e7d32;");
        }

        reasonsList->clear();
        for (int i = 0; i < (int)result.reasons.size(); i++)
            reasonsList->addItem(QString::fromStdString(result.reasons[i]));
    }

    // [Member 3]  Buttons "Teach: Spam" and "Teach: Not Spam"
    void teachSpam()    { teach(true); }
    void teachNotSpam() { teach(false); }

    void teach(bool isSpam)
    {
        string email = emailBox->toPlainText().toStdString();
        if (email.empty())
            return;
        filter.learn(email, isSpam);                         // put the words in the Trie
        filter.saveToFile("train.txt", email, isSpam);       // remember it next time
        checkEmail();
        searchWords();
    }

    // [Member 2]  Typing in the search box (runs on every letter)
    void searchWords()
    {
        string prefix = searchBox->text().toLower().toStdString();
        vector<string> found = filter.search(prefix);

        wordsList->clear();
        for (int i = 0; i < (int)found.size(); i++)
        {
            TrieNode* node = filter.findWord(found[i]);
            wordsList->addItem(QString::fromStdString(found[i]) +
                               "   (spam " + QString::number(node->spamCount) +
                               ", ham " + QString::number(node->hamCount) + ")");
        }
    }
};

#endif

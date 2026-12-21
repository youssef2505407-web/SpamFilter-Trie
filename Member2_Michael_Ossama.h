// Member2_Michael_Ossama.h  -  my part of the Email Spam Filter (Trie)
// Member 2: Michael Ossama  -  searching the Trie + showing the results
//
// These functions live in the team project in 3 files:
//   Trie.h        : findPrefixOf, wordsStartingWith, collectWords
//   SpamFilter.h  : search, findWord
//   MainWindow.h  : checkEmail, searchWords

// ======================= Trie.h =======================

    // Is a stored word the beginning of 'word'?   "viagra" -> "viagr"   (or "" if not)
    string findPrefixOf(string word)
    {
        TrieNode* current = root;
        for (int i = 0; i < (int)word.size(); i++)
        {
            current = current->children[word[i] - 'a'];
            if (current == NULL)
                return "";
            if (current->isEndOfWord)
                return word.substr(0, i + 1);
        }
        return "";
    }

    // All words that start with 'prefix', in a..z order
    vector<string> wordsStartingWith(string prefix)
    {
        vector<string> result;
        TrieNode* start = find(prefix);
        if (start != NULL)
            collectWords(start, prefix, result);
        return result;
    }

private:
    // Preorder: the node first, then its children a..z
    void collectWords(TrieNode* node, string word, vector<string>& result)
    {
        if (node->isEndOfWord)
            result.push_back(word);
        for (int i = 0; i < 26; i++)
            if (node->children[i] != NULL)
                collectWords(node->children[i], word + char('a' + i), result);
    }

// ======================= SpamFilter.h =======================

    // For the search box: all learned words that start with 'prefix'
    vector<string> search(string prefix) { return words.wordsStartingWith(prefix); }
    TrieNode* findWord(string word)       { return words.find(word); }

// ======================= MainWindow.h =======================

    // Button "Check"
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

    // Typing in the search box (runs on every letter)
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

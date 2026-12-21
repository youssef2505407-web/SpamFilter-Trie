// SpamFilter.h  -  learns from emails and checks new ones     [Members 3 and 4]
//
// Two Tries:
//   words     : every word from the training emails + its spam / ham counts
//   blacklist : bad beginnings of words ("viagr", "lotter", ...)
#ifndef SPAMFILTER_H
#define SPAMFILTER_H

#include <fstream>
#include <cctype>
#include "Trie.h"

// [Member 4]  What check() gives back
class CheckResult
{
public:
    bool isSpam;
    int spamPercent;            // 0 .. 100
    vector<string> reasons;     // one line per word: why it voted
};

class SpamFilter
{
private:
    Trie words;
    Trie blacklist;

public:
    // [Member 4]  The blacklist: words starting with these are spam
    SpamFilter()
    {
        blacklist.insert("viagr", true);
        blacklist.insert("lotter", true);
        blacklist.insert("casino", true);
        blacklist.insert("jackpot", true);
        blacklist.insert("bitcoi", true);
    }

    // ===================== Member 3: learning =====================

    // "Win FREE cash!!" -> { "win", "free", "cash" }   (lowercase, letters only, 3+ letters)
    vector<string> splitIntoWords(string text)
    {
        vector<string> result;
        string word = "";
        text += " ";                                    // so the last word also ends
        for (int i = 0; i < (int)text.size(); i++)
        {
            char c = tolower((unsigned char)text[i]);   // (unsigned char): safe for any letter
            if (c >= 'a' && c <= 'z')
                word += c;
            else
            {
                if (word.size() >= 3)
                    result.push_back(word);
                word = "";
            }
        }
        return result;
    }

    // Every word of the email goes into the Trie with +1 spam or +1 ham
    void learn(string text, bool isSpam)
    {
        vector<string> list = splitIntoWords(text);
        for (int i = 0; i < (int)list.size(); i++)
            words.insert(list[i], isSpam);
    }

    // Read train.txt. Every line is  "spam | text"  or  "ham | text"
    void learnFromFile(string fileName)
    {
        ifstream file(fileName);
        string line;
        while (getline(file, line))
        {
            if (line.substr(0, 4) == "spam")
                learn(line.substr(4), true);
            else if (line.substr(0, 3) == "ham")
                learn(line.substr(3), false);
        }
    }

    // Add the email to the end of train.txt so it is remembered next time
    void saveToFile(string fileName, string text, bool isSpam)
    {
        for (int i = 0; i < (int)text.size(); i++)
            if (text[i] == '\n' || text[i] == '\r')
                text[i] = ' ';                          // keep the email on one line
        ofstream file(fileName, ios::app);
        file << (isSpam ? "spam | " : "ham | ") << text << "\n";
    }

    // ===================== Member 4: checking =====================

    // Every word votes:
    //   starts with a blacklisted prefix -> 3 spam points
    //   seen more in spam than in ham    -> 1 spam point
    //   seen more in ham than in spam    -> 1 ham point
    //   new word or equal                -> no vote
    // spam % = spam points / all points.   50% or more = SPAM
    CheckResult check(string text)
    {
        CheckResult result;
        int spamPoints = 0;
        int hamPoints = 0;

        vector<string> list = splitIntoWords(text);
        for (int i = 0; i < (int)list.size(); i++)
        {
            string word = list[i];
            string badPrefix = blacklist.findPrefixOf(word);
            TrieNode* node = words.find(word);

            if (badPrefix != "")
            {
                spamPoints += 3;
                result.reasons.push_back(word + "  ->  SPAM x3 (blacklist: " + badPrefix + ")");
            }
            else if (node == NULL || !node->isEndOfWord)
                result.reasons.push_back(word + "  ->  new word, no vote");
            else if (node->spamCount > node->hamCount)
            {
                spamPoints++;
                result.reasons.push_back(word + "  ->  SPAM (spam " + to_string(node->spamCount) +
                                                ", ham " + to_string(node->hamCount) + ")");
            }
            else if (node->hamCount > node->spamCount)
            {
                hamPoints++;
                result.reasons.push_back(word + "  ->  ham (spam " + to_string(node->spamCount) +
                                                ", ham " + to_string(node->hamCount) + ")");
            }
            else
                result.reasons.push_back(word + "  ->  equal, no vote");
        }

        if (spamPoints + hamPoints == 0)
            result.spamPercent = 0;
        else
            result.spamPercent = spamPoints * 100 / (spamPoints + hamPoints);
        result.isSpam = result.spamPercent >= 50;
        return result;
    }

    // [Member 2]  For the search box: all learned words that start with 'prefix'
    vector<string> search(string prefix) { return words.wordsStartingWith(prefix); }
    TrieNode* findWord(string word)       { return words.find(word); }
};

#endif

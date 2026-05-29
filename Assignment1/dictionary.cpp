/*
* Name: Jacques Lebrun Fleuristin
* Email: fjacques-lebrun@myseneca.ca
* Student Id: 102974243
* Date: 05-27-2026
* Citation:
* I declare that this submission is the result of my own work and I only copied the code that my professor
provided to complete my assignments. This submitted piece of work has not been shared with any other student
or 3rd party content provider.
*/

#include "dictionary.h"
#include "settings.h"
#include <fstream>
#include <sstream>
#include <utility>
#include <iostream>
#include <iomanip>

namespace seneca {

    // ------------------------------------------------------------------ helpers

    static std::string trim(const std::string& s) {
        size_t start = s.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) return {};
        size_t end = s.find_last_not_of(" \t\r\n");
        return s.substr(start, end - start + 1);
    }

    // Parse one CSV line: word,pos,definition
    // The definition may be quoted and contain commas.
    static bool parseLine(const std::string& line,
                          std::string& word,
                          std::string& pos,
                          std::string& def)
    {
        if (line.empty()) return false;

        // Field 1: word  (up to first comma)
        size_t p1 = line.find(',');
        if (p1 == std::string::npos) return false;
        word = trim(line.substr(0, p1));

        // Field 2: pos  (between first and second comma)
        size_t p2 = line.find(',', p1 + 1);
        if (p2 == std::string::npos) return false;
        pos = trim(line.substr(p1 + 1, p2 - p1 - 1));

        // Field 3: definition (rest of line; may be quoted)
        def = line.substr(p2 + 1);
        if (!def.empty() && def.front() == '"') {
            // Strip surrounding quotes and un-escape "" -> "
            def = def.substr(1);
            if (!def.empty() && def.back() == '"')
                def.pop_back();
            // Replace escaped double-quotes
            std::string result;
            result.reserve(def.size());
            for (size_t i = 0; i < def.size(); ++i) {
                if (def[i] == '"' && i + 1 < def.size() && def[i + 1] == '"') {
                    result += '"';
                    ++i;
                } else {
                    result += def[i];
                }
            }
            def = result;
        }
        def = trim(def);
        return !word.empty();
    }

    // ------------------------------------------------------------------ POS map

    PartOfSpeech Dictionary::parsePOS(const std::string& pos) {
        if (pos == "n."      || pos == "n. pl.") return PartOfSpeech::Noun;
        if (pos == "adv.")                        return PartOfSpeech::Adverb;
        if (pos == "a.")                          return PartOfSpeech::Adjective;
        if (pos == "v."      || pos == "v. i."  ||
            pos == "v. t."   || pos == "v. t. & i.")
                                                  return PartOfSpeech::Verb;
        if (pos == "prep.")                       return PartOfSpeech::Preposition;
        if (pos == "pron.")                       return PartOfSpeech::Pronoun;
        if (pos == "conj.")                       return PartOfSpeech::Conjunction;
        if (pos == "interj.")                     return PartOfSpeech::Interjection;
        return PartOfSpeech::Unknown;
    }

    static const char* posToString(PartOfSpeech pos) {
        switch (pos) {
            case PartOfSpeech::Noun:         return "noun";
            case PartOfSpeech::Pronoun:      return "pronoun";
            case PartOfSpeech::Adjective:    return "adjective";
            case PartOfSpeech::Adverb:       return "adverb";
            case PartOfSpeech::Verb:         return "verb";
            case PartOfSpeech::Preposition:  return "preposition";
            case PartOfSpeech::Conjunction:  return "conjunction";
            case PartOfSpeech::Interjection: return "interjection";
            default:                         return "";
        }
    }

    // ------------------------------------------------------------------ private

    void Dictionary::clear() {
        delete[] m_words;
        m_words = nullptr;
        m_count = 0;
    }

    void Dictionary::copyFrom(const Dictionary& other) {
        if (other.m_count == 0) {
            m_words = nullptr;
            m_count = 0;
            return;
        }
        m_count = other.m_count;
        m_words = new Word[m_count];
        for (size_t i = 0; i < m_count; ++i)
            m_words[i] = other.m_words[i];
    }

    // ------------------------------------------------------------------ ctors

    Dictionary::Dictionary(const char* filename) {
        // First pass: count lines so we can allocate exactly enough memory
        std::ifstream file(filename);
        if (!file.is_open()) return;

        size_t count = 0;
        std::string line;
        while (std::getline(file, line))
            if (!line.empty()) ++count;

        if (count == 0) return;

        m_words = new Word[count];
        m_count = 0;

        // Second pass: parse and store
        file.clear();
        file.seekg(0);
        while (std::getline(file, line)) {
            std::string word, pos, def;
            if (!parseLine(line, word, pos, def)) continue;
            m_words[m_count].m_word       = word;
            m_words[m_count].m_definition = def;
            m_words[m_count].m_pos        = parsePOS(pos);
            ++m_count;
        }
    }

    Dictionary::~Dictionary() {
        clear();
    }

    Dictionary::Dictionary(const Dictionary& other) {
        copyFrom(other);
    }

    Dictionary& Dictionary::operator=(const Dictionary& other) {
        if (this != &other) {
            clear();
            copyFrom(other);
        }
        return *this;
    }

    Dictionary::Dictionary(Dictionary&& other) noexcept
        : m_words(other.m_words), m_count(other.m_count)
    {
        other.m_words = nullptr;
        other.m_count = 0;
    }

    Dictionary& Dictionary::operator=(Dictionary&& other) noexcept {
        if (this != &other) {
            clear();
            m_words       = other.m_words;
            m_count       = other.m_count;
            other.m_words = nullptr;
            other.m_count = 0;
        }
        return *this;
    }

    // ------------------------------------------------------------------ search

    void Dictionary::searchWord(const char* word) const {
        bool found = false;

        for (size_t i = 0; i < m_count; ++i) {
            // Case-insensitive compare
            const std::string& w = m_words[i].m_word;
            if (w.size() != std::string(word).size()) continue;

            bool match = true;
            for (size_t c = 0; c < w.size(); ++c) {
                if (std::tolower((unsigned char)w[c]) !=
                    std::tolower((unsigned char)word[c])) {
                    match = false;
                    break;
                }
            }
            if (!match) continue;

            if (!found) {
                // First hit: print word and first definition
                std::cout << m_words[i].m_word;
                if (g_settings.m_verbose &&
                    m_words[i].m_pos != PartOfSpeech::Unknown)
                    std::cout << " - (" << posToString(m_words[i].m_pos) << ") ";
                else
                    std::cout << " - ";
                std::cout << m_words[i].m_definition << '\n';
                found = true;

                if (!g_settings.m_show_all) return;
            } else {
                // Subsequent hits: indent by length of word
                std::string indent(m_words[i].m_word.size(), ' ');
                std::cout << indent;
                if (g_settings.m_verbose &&
                    m_words[i].m_pos != PartOfSpeech::Unknown)
                    std::cout << " - (" << posToString(m_words[i].m_pos) << ") ";
                else
                    std::cout << " - ";
                std::cout << m_words[i].m_definition << '\n';
            }
        }

        if (!found)
            std::cout << "Word '" << word << "' was not found in the dictionary.\n";
    }

} // namespace seneca

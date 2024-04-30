#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string.h>
#include <string>
#include <unordered_set>
#include <unordered_map>
#include <vector>

#define Diff_Words "/srv/datasets/dale-chall_familiar_words.txt"
#define Syllables_Words "/srv/datasets/syllables.txt"

double ari_calc(double words, double sentences, double characters, bool v) {
  double ari =
      (4.71 * (characters / words)) + (0.5 * (words / sentences)) - 21.43;
  if (v) {
    std::cout << characters << " characters " << words << " words " << sentences
              << " sentences" << std::endl;
  }
  std::cout << std::fixed << std::setprecision(3) << ari << std::endl;
  return ari;
}

double cli_calc(double words, double sentences, double characters, bool v) {
  double cli = (0.0588 * 100 * (characters / words)) -
               (0.296 * 100 * (sentences / words)) - 15.8;
  if (v) {
    std::cout << characters << " characters " << words << " words " << sentences
              << " sentences" << std::endl;
  }
  std::cout << std::fixed << std::setprecision(3) << cli << std::endl;
  return cli;
}

double dcrs_calc(double &words, double &sentences, double &difficult, bool &v) {
  double dcrs =
      (0.1579 * 100 * (difficult / words)) + (0.0496 * (words / sentences));
  if (v) {
    std::cout << words << " words " << sentences << " sentences " << difficult
              << " difficult words" << std::endl;
  }
  std::cout << std::fixed << std::setprecision(3) << dcrs << std::endl;
  return dcrs;
}

double fkgl_calc(double words, double sentences, double syllables, bool v) {
  double fkgl =
      (0.39 * (words / sentences)) + (11.8 * (syllables / words)) - 15.59;
  if (v) {
    std::cout << words << " words " << sentences << " sentences " << syllables
              << " syllables" << std::endl;
  }
  std::cout << std::fixed << std::setprecision(3) << fkgl << std::endl;
  return fkgl;
}
double gfi_calc(double words, double sentences, double complex_words, bool v) {
  double gfi = 0.4 * ((words / sentences) + (100 * (complex_words / words)));
  if (v) {
    std::cout << words << " words " << sentences << " sentences "
              << complex_words << " complex words" << std::endl;
  }
  std::cout << std::fixed << std::setprecision(3) << gfi << std::endl;
  return gfi;
}

double smog_calc(double sentences, double complex_words, bool v) {
  double smog = 1.0430 * sqrt(complex_words * (30 / sentences)) + 3.1291;
  if (v) {
    std::cout << sentences << " sentences " << complex_words << " complex words"
              << std::endl;
  }
  std::cout << std::fixed << std::setprecision(3) << smog << std::endl;
  return smog;
}

int count_Sentences(std::string &word) {
  int counter = 0;
  int word_size = word.size();
  if (word[word_size - 1] == '.' || word[word_size - 1] == '?' ||
      word[word_size - 1] == '!') {
    counter++;
  }
  if (word[word_size - 2] == '.' || word[word_size - 2] == '?' ||
      word[word_size - 2] == '!') {
    if (word[word_size - 1] == '\"' || word[word_size - 1] == '\'') {
      counter++;
    }
  }
  if(word == "." || word == "!" || word == "?"){
    counter++;
  }
  return counter;
}

int Diff_Counter(std::string &word, std::unordered_set<std::string> &Diff_List) {
  double diff_words = 0;
  std::transform(word.begin(), word.end(),
                 word.begin(),  // convert everything into lowercase
                 [](char c) { return std::tolower(c); });
  auto it = Diff_List.find(word);
  if (it != Diff_List.end()) {
    diff_words++;
  }
  return diff_words;
}

std::string Exact_Word(std::string &word) {  // find characters
  std::string characters =
      "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz-\'";
  std::string new_word;
  for (char &ch : word) {
    if (characters.find(ch) != std::string::npos) {
      new_word += ch;
    }
  }
  for (size_t i = 0; i < new_word.size(); ++i) {
    if (new_word.back() == '\'' || new_word.back() == '-') {
      new_word.erase(new_word.size() - 1, 1);
    }
    if (new_word.front() == '\'' || new_word.front() == '-') {
      new_word.erase(0, 1);
    }
  }
  return new_word;
}

int main(int argc, char *argv[]) {
  bool ari = false, cli = false, dcrs = false, fkgl = false, gfi = false,
       smog = false, v = false;
  for (int k = 0; k < argc; ++k) {
    if (strcmp(argv[k], "ari") == 0) {
      ari = true;
    }
    if (strcmp(argv[k], "cli") == 0) {
      cli = true;
    }
    if (strcmp(argv[k], "dcrs") == 0) {
      dcrs = true;
    }
    if (strcmp(argv[k], "fkgl") == 0) {
      fkgl = true;
    }
    if (strcmp(argv[k], "gfi") == 0) {
      gfi = true;
    }
    if (strcmp(argv[k], "smog") == 0) {
      smog = true;
    }
  }
  std::ifstream Diff_File(Diff_Words);
  std::unordered_set<std::string> Diff_List;
  std::string easy_words;
  if (dcrs) {
    while (getline(Diff_File, easy_words)) {  // Finds the Difficults from File
      std::transform(easy_words.begin(), easy_words.end(), easy_words.begin(),
                     [](char c) { return std::tolower(c); });
      Diff_List.insert(easy_words);
    }
  }
  std::unordered_map<std::string, int> Syllable_List;
  std::ifstream Syllables_File(Syllables_Words);
  std::string syllable_word;
  if (fkgl || gfi || smog) {
    while (getline(Syllables_File, syllable_word)) {
      int syllables = 0;
      std::string new_syllable_word;
      for (char c : syllable_word) {
        if (c == ';') {
          syllables++;
        } else {
          new_syllable_word += c;
        }
      }
      syllables++;
      std::transform(new_syllable_word.begin(), new_syllable_word.end(),
                     new_syllable_word.begin(),
                     [](char l) { return std::tolower(l); });
      auto it =
          Syllable_List.find(new_syllable_word);  // greater syllable checker
      if (it != Syllable_List.end()) {
        if (syllables >= Syllable_List[new_syllable_word]) {
          Syllable_List[new_syllable_word] = syllables;
        }
      } else {
        Syllable_List[new_syllable_word] = syllables;  // makes a new index
      }
    }
  }
  std::string word;
  double total_words = 0, total_sentences = 0, total_characters = 0,
         total_easy = 0, total_syllables = 0, total_complex_words = 0;

  while (std::cin >> word) {
    total_sentences += count_Sentences(word);
    std::string new_word = Exact_Word(word);
    if (!new_word.empty()) {  // total words and characters
      ++total_words;
      total_characters += new_word.size();
    }
    total_easy += Diff_Counter(new_word, Diff_List);  // diffuclt word finder
    if (fkgl || gfi || smog) {
      auto it = Syllable_List.find(new_word);  // syllable finder
      if (it != Syllable_List.end()) {
        total_syllables += Syllable_List[new_word];
        if (gfi || smog) {
          if (it->second >= 3) {
            total_complex_words++;
          }
        }
      } else if (it == Syllable_List.end()) {
        double math_syll = ceil(new_word.size() / 5.0);
        total_syllables += math_syll;
        if (gfi || smog) {
          if (math_syll >= 3) {
            total_complex_words++;
          }
        }
      }
    }
  }
  for (int i = 0; i < argc; ++i) {
    if (strcmp(argv[i], "-v") == 0) {
      v = true;
    }
  }
  if (ari) {
    ari_calc(total_words, total_sentences, total_characters, v);
  }
  if (cli) {
    cli_calc(total_words, total_sentences, total_characters, v);
  }
  if (dcrs) {
    double total_difficult = total_words - total_easy;
    dcrs_calc(total_words, total_sentences, total_difficult, v);
  }
  if (fkgl) {
    fkgl_calc(total_words, total_sentences, total_syllables, v);
  }
  if (gfi) {
    gfi_calc(total_words, total_sentences, total_complex_words, v);
  }
  if (smog) {
    smog_calc(total_sentences, total_complex_words, v);
  }
  return 0;
}
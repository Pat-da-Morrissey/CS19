#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string.h>
#include <string>
#include <tuple>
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

double dcrs_calc(double words, double sentences, double difficult, bool v) {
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

int count_Sentences(std::string word, int word_size) {
  int counter = 0;
  if (word[word_size - 1] == '.' || word[word_size - 1] == '?' ||
      word[word_size - 1] == '!') {
    if (word[word_size - 2] != '.') {
      counter++;
    }
  }
  if (word[word_size - 2] == '.' || word[word_size - 2] == '?' ||
      word[word_size - 2] == '!') {
    if (word[word_size - 1] != '"') {
      counter++;
    }
  }
  return counter;
}

int Diff_Counter(std::string &word, std::vector<std::string> Diff_List) {
  double diff_words = 0;
  std::transform(word.begin(), word.end(),
                 word.begin(), // convert everything into lowercase
                 [](char c) { return std::tolower(c); });
  auto it = std::find(Diff_List.begin(), Diff_List.end(), word);
  if (it != Diff_List.end()) {
    diff_words++;
  }
  return diff_words;
}

std::string Exact_Word(std::string word) { // find characters
  std::string characters =
      "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz-'";
  std::string new_word;
  for (char &ch : word) {
    if (characters.find(ch) != std::string::npos) {
      new_word += ch;
    }
  }
  if (new_word.back() == '\'') {
    new_word.erase(new_word.size() - 1, 1);
  }
  if (new_word.front() == '\'') {
    new_word.erase(0, 1);
  }
  return new_word;
}

int main(int argc, char *argv[]) {
  std::ifstream Diff_File(Diff_Words);
  std::ifstream Syllables_File(Syllables_Words);
  std::vector<std::string> Diff_List;
  std::unordered_map<std::string, int> Syllable_List;
  std::string easy_words;
  std::string syllable_word;
  int syllables = 0;
  while (getline(Diff_File, easy_words)) { // Finds the Difficults from File
    std::transform(easy_words.begin(), easy_words.end(), easy_words.begin(),
                   [](char c) { return std::tolower(c); });
    Diff_List.push_back(easy_words);
  }
  while (getline(Syllables_File, syllable_word)) {
    Syllable_List.
  }

  bool ari, cli, dcrs, fkgl, gfi, smog, v = false;
  std::vector<std::string> words_list;
  std::string word;
  double total_words, total_sentences, total_characters, total_easy,
      total_syllables, total_complex_words = 0;

  while (std::cin >> word) {
    int word_size = word.size();
    words_list.push_back(word);
    ++total_words;
    total_sentences += count_Sentences(word, word_size);
    std::string new_word = Exact_Word(word);
    total_characters += new_word.size();
    total_easy += Diff_Counter(new_word, Diff_List);
  }
  for (int i = 0; i < argc; ++i) {
    if (strcmp(argv[i], "-v") == 0) {
      v = true;
    }
  }
  for (int k = 0; k < argc; ++k) {
    if (strcmp(argv[k], "ari") == 0) {
      double ari = ari_calc(total_words, total_sentences, total_characters, v);
    }
    if (strcmp(argv[k], "cli") == 0) {
      double cli = cli_calc(total_words, total_sentences, total_characters, v);
    }
    if (strcmp(argv[k], "dcrs") == 0) {
      double total_difficult = total_words - total_easy;
      double dcrs = dcrs_calc(total_words, total_sentences, total_difficult, v);
    }
    if (strcmp(argv[k], "fkgl") == 0) {
      double fkgl = fkgl_calc(total_words, total_sentences, total_syllables, v);
    }
    if (strcmp(argv[k], "gfi") == 0) {
      double gfi =
          gfi_calc(total_words, total_sentences, total_complex_words, v);
    }
    if (strcmp(argv[k], "smog") == 0) {
      double smog = smog_calc(total_sentences, total_complex_words, v);
    }
  }
  return 0;
}
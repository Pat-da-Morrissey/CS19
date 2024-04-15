#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <string.h>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <vector>

// bool mode_checker(int argc, char *argv[], bool smog) {
//   bool Flag = false;
//   for (int i = 0; i < argc; ++i) {
//     if (strcmp(argv[i], "ari") == 0) {
//       Flag = true;
//     } else if (strcmp(argv[i], "cli") == 0) {
//       Flag = true;
//     } else if (strcmp(argv[i], "dcrs") == 0) {
//       Flag = true;
//     } else if (strcmp(argv[i], "fkgl") == 0) {
//       Flag = true;
//     } else if (strcmp(argv[i], "gfi") == 0) {
//       Flag = true;
//     } else if (strcmp(argv[i], "smog") == 0) {
//       smog = true;
//       Flag = true;
//     }
//   }
//   return Flag;
// }

// int smog(){

// }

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

std::string Exact_Word(std::string word) { // find characters
  std::string characters =
      "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz'-";
  int characters_size = characters.size();
  for (int i = 0; i < word.size(); ++i) {
    if (characters.find(word[i]) == std::string::npos) {
      word.erase(i, 1);
    }
  }
  return word;
}

int main(int argc, char *argv[]) {
  bool ari, cli, dcrs, fkgl, gfi, smog, v = false;
  // bool Flag = mode_checker(argc, argv, smog);
  // cli = mode_checker(argc, argv);
  // dcrs = mode_checker(argc, argv);
  // fkgl = mode_checker(argc, argv);
  // gfi = mode_checker(argc, argv);
  // smog = mode_checker(argc, argv);
  // v = mode_checker(argc, argv);

  if (smog == true) {
    std::cout << "you are in smog mode" << std::endl;
  }
  if (v == true) {
    std::cout << "you are in -v mode" << std::endl;
  }
  std::vector<std::string> words_list;
  std::string word;
  int index = 0;
  int sentences = 0;
  int total_characters = 0;
  while (std::cin >> word) {
    int word_size = word.size();

    words_list.push_back(word);
    ++index;
    sentences += count_Sentences(word, word_size);
    std::string new_word = Exact_Word(word);
    total_characters += new_word.size();
  }
  std::cout << "Words: " << index << "  Sentences: " << sentences
            << " Characters: " << total_characters << std::endl;
}
#include <fstream>
#include <iostream>
#include <ostream>
#include <stdexcept>
#include <unordered_map>

constexpr char STRING_START = 0;
constexpr char STRING_END = -1;

class TrieNode {
public:
  using Map = std::unordered_map<char, TrieNode *>;

  TrieNode(char p_identity) : m_identity{p_identity}, m_map{} {}

  TrieNode *next(char c) {
    try {
      return m_map.at(c);
    } catch (std::out_of_range e) {
      TrieNode *node = new TrieNode{c};
      m_map[c] = node;
      return node;
    }
  }

  char identity() { return m_identity; }

  void consume_string(const std::string_view &view) {
    if (view.empty()) {
      next(STRING_END);
      return;
    }
    auto head = view[0];
    auto next_node = next(head);
    auto subview = view.substr(1, view.size() - 1);
    next_node->consume_string(subview);
  }

  Map::const_iterator next_cbegin() { return m_map.cbegin(); }
  Map::const_iterator next_cend() { return m_map.cend(); }
  size_t next_count() { return m_map.size(); }

private:
  char m_identity;
  Map m_map;
};

void print_trie(std::ostream &p_out, TrieNode *p_trie, int p_depth = 0) {
  if (p_trie == nullptr) {
    return;
  }
  for (int i = 0; i < p_depth; i++) {
    p_out << "  ";
  }
  switch (p_trie->identity()) {
  case STRING_START:
    p_out << "<start>:\n";
    break;
  case STRING_END:
    p_out << "<end>:\n";
    break;
  default:
    p_out << p_trie->identity() << ":\n";
  }
  int next_depth = p_depth + 1;
  for (auto i = p_trie->next_cbegin(); i != p_trie->next_cend(); i++) {
    print_trie(p_out, i->second, next_depth);
  }
}

void trie_to_regex(std::ostream &p_out, TrieNode *p_trie) {
  if (p_trie == nullptr) {
    return;
  }
  // alt_expr := id(?:<alt_expr>|<alt_expr>|...)
  char id = p_trie->identity();

  switch (id) {
  case STRING_START:
    p_out << '^';
    break;
  case STRING_END:
    p_out << '$';
    return;
  case '.':
    p_out << "\\.";
    break;
  default:
    p_out << id;
  }

  switch (p_trie->next_count()) {
  case 0:
    return;
  case 1:
    trie_to_regex(p_out, p_trie->next_cbegin()->second);
    return;
  default:
    p_out << "(";
    for (auto i = p_trie->next_cbegin(); i != p_trie->next_cend(); i++) {
      if (i != p_trie->next_cbegin()) {
        p_out << '|';
      }
      trie_to_regex(p_out, i->second);
    }
    p_out << ')';
  }
}

void test() {
  TrieNode *start = new TrieNode{STRING_START};
  start->consume_string("foo");
  start->consume_string("foa");
  start->consume_string("fa");
  start->consume_string("f");
  start->consume_string("fob");
  print_trie(std::cout, start);
  trie_to_regex(std::cout, start);
}

int main() {
  TrieNode *start = new TrieNode{STRING_START};
  std::ifstream news{"news_domains.csv"};

  std::string line;
  news >> line;

  while (not news.eof()) {
    news >> line;
    start->consume_string(line);
  }

  news.close();

  std::ofstream re{"re.txt"};
  trie_to_regex(re, start);
  re.close();
}

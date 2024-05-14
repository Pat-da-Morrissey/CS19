#ifndef as11_cs19_linked_list_H_
#define as11_cs19_linked_list_H_
#include <initializer_list>
#include <iostream>

namespace cs19 {

template <typename T> class LinkedList {
  // private members:
  struct Node {
    T data;
    Node *next = nullptr;
    Node *prev = nullptr;
  };
  Node *head_ = nullptr;
  Node *tail_ = nullptr;
  std::size_t size_ = 0;

 public:
  LinkedList(){}

  LinkedList(std::initializer_list<T> init_list) {
    for (const T &val : init_list)
      this->push_back(val);
  }

  LinkedList(const LinkedList &another) {
    Node *cur = another.head_;
    for (size_t i = 0; i < another.size_; ++i) {
      this->push_back(cur->data);
      cur = cur->next;
    }
  }
  ~LinkedList() {
    while (this->head_) {            // for every head
      Node *old_head = this->head_;  // find the last head
      this->head_ = old_head->next;  // reassign the next
      delete old_head;               // delete
    }
  }
  std::size_t size() const { return size_; }
  bool empty() const { return (size_ == 0); }

  T &front() const {
    if (size_ == 0) {
      throw std::logic_error("The List is empty");
    }
    return this->head_->data; 
  }
  T &back() const { 
    if (size_ == 0) {
      throw std::logic_error("The List is empty");
    }
    return this->tail_->data; }
  void push_back(const T &val) {
    Node *new_node = new Node{val};
    if (this->size_ == 0) {
      this->head_ = this->tail_ = new_node;
    } else {
      this->tail_->next = new_node;
      new_node->prev = this->tail_;
      this->tail_ = new_node;
    }
    ++this->size_;
  }
  void push_front(const T &val) {
    Node *new_node = new Node{val};
    if (this->size_ == 0) {
      this->head_ = this->tail_ = new_node;
    } else {
      new_node->next = this->head_;
      this->head_->prev = new_node;
      this->head_ = new_node;
    }
    ++this->size_;
  }
  void pop_front() {
    if (size_ == 0) {
      throw std::logic_error("The List is empty");
    }
    if (size_ == 1) {
      delete head_;
      this->head_ = this->tail_ = nullptr;
      --this->size_;
    }
    if (size_ > 1) {
      Node *fin_delet = this->head_;
      this->head_->next->prev = nullptr;
      this->head_ = this->head_->next;
      delete fin_delet;
      --this->size_;
    }
  }
  void pop_back() {
    if (size_ == 0) {
      throw std::logic_error("The List is empty");
    }
    if (size_ == 1) {
      delete head_;
      this->head_ = this->tail_ = nullptr;
      --this->size_;
    }
    if (size_ > 1) {
      Node *fin_delet = this->tail_;
      this->tail_->prev->next = nullptr;
      this->tail_ = this->tail_->prev;
      delete fin_delet;
      --this->size_;
    }
  }
  void resize(std::size_t re_size) {
    std::size_t newsize = size_ - re_size;
    if (re_size < size_) {
      for (size_t i = 0; i < newsize; ++i) {
        pop_back();
      }
    } else {
      for (size_t k = 0; k < -newsize; ++k) {
        Node *new_node = new Node{};
        this->tail_->next = new_node;
        new_node->prev = this->tail_;
        this->tail_ = new_node;
        this->size_++;
      }
    }
  }
  void resize(std::size_t re_size, const T &val) {
    if (re_size < size_) {
      std::size_t newsize = size_ - re_size;
      for (size_t i = 0; i < newsize; ++i)
        pop_back();
    }
    if (re_size > size_) {
      std::size_t newsize = size_ + re_size;
      for (std::size_t i = size_; i < newsize; ++i)
        push_back(val);
    }
  }
  void clear() {
    size_t size = size_;
    for (size_t i = 0; i < size; ++i)
      pop_back();
  }
  void remove(const T &val) {
    for (Node *cur = this->head_; cur; cur = cur->next) {
      if (val == cur->data) {
        if (cur == this->tail_) {
          pop_back();
          break;
        } else {
          Node *delet = cur;
          if (delet->prev != nullptr) {
            cur->prev->next = delet->next;
            cur->next->prev = delet->prev;
          } else {
            head_ = cur->next;
          }
          cur = cur->next;
          delete delet;
        }
      }
    }
  }
  void unique() {
    if (size_ > 0) {
      for (Node *cur = this->head_->next; cur; cur = cur->next) {
        if (cur->data == cur->prev->data) {
          if (cur == this->tail_) {
            pop_back();
            break;
          } else {
            Node *delet = cur->prev;
            if (delet->prev != nullptr) {
              delet->prev->next = cur;
              cur->prev = delet->prev;
              delete delet;
            } else {
              pop_front();
            }
          }
        }
      }
    }
  }
  void reverse() {
    for (Node *cur = this->tail_; cur; cur = cur->prev) {
      push_back(cur->data);
    }
    for (size_t i = 0; i < size_; ++i) {
      pop_front();
    }
  }
  LinkedList &operator=(std::initializer_list<T> list) {
    this->clear();
    for (auto element : list) {
      push_back(element);
    }
    return *this;
  }
  LinkedList &operator=(const LinkedList &another) {
    this->clear();
    Node *that_cur = another.head_;
    for (size_t i = 0; i < another.size_; ++i) {
      push_back(that_cur->data);
      that_cur = that_cur->next;
    }
    return *this;
  }
  bool operator==(const LinkedList &another) const {
    if (this->size_ != another.size()) {
      return false;
    } else {
      Node *that_cur = another.head_;
      for (Node *this_cur = this->head_; this_cur; this_cur = this_cur->next) {
        if (this_cur->data != that_cur->data) {
          return false;
        }
        that_cur = that_cur->next;
      }
    }
    return true;
  }
  bool operator!=(const LinkedList &another) const {
    return !(this == &another);
  }
  friend std::ostream &operator<<(std::ostream &operate,
                                  const LinkedList &list) {
    operate << "[";
    for (Node *cur = list.head_; cur; cur = cur->next) {
      operate << cur->data;
      if (cur->next)
        operate << ", ";
    }
    operate << ']';
    return operate;
  }
};

}  // namespace cs19

#endif  // as11_cs19_linked_list_H_
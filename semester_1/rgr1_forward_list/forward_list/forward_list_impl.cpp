#include "forward_list_impl.h"

ForwardList::Iterator ForwardList::begin() {
    return Iterator(before_head_.next_);
}

ForwardList::Iterator ForwardList::end() {
    return Iterator(nullptr);
}

ForwardList::ConstIterator ForwardList::begin() const {
    return ConstIterator(before_head_.next_);
}

ForwardList::ConstIterator ForwardList::end() const {
    return ConstIterator(nullptr);
}

ForwardList::ConstIterator ForwardList::cbegin() const {
    return ConstIterator(before_head_.next_);
}

ForwardList::ConstIterator ForwardList::cend() const {
    return ConstIterator(nullptr);
}

ForwardList::Iterator ForwardList::before_begin() {
    return Iterator(&before_head_);
}

ForwardList::ConstIterator ForwardList::before_begin() const {
    return ConstIterator(&before_head_);
}

ForwardList::ConstIterator ForwardList::cbefore_begin() const {
    return ConstIterator(&before_head_);
}

ForwardList::ForwardList() {};

ForwardList::ForwardList(const ForwardList& other) {
    Node* tail = &before_head_;
    for (Node* curr = other.before_head_.next_; curr != nullptr; curr = curr->next_) {
        tail->next_ = new Node(curr->value_);
        tail = tail->next_;
    }
}

ForwardList::ForwardList(size_t count, int32_t value) {
    Node* tail = &before_head_;
    for (size_t i = 0; i < count; ++i) {
        tail->next_ = new Node(value);
        tail = tail->next_;
    }
}

ForwardList::ForwardList(std::initializer_list<int32_t> init) {
    Node* tail = &before_head_;
    for (int32_t value : init) {
        tail->next_ = new Node(value);
        tail = tail->next_;
    }
}

void ForwardList::PushFront(int32_t value) {
    Node* new_head = new Node(value);
    new_head->next_ = before_head_.next_;
    before_head_.next_ = new_head;
}

void ForwardList::PopFront() {
    if (before_head_.next_ == nullptr) {
        return;
    }
    Node* to_delete = before_head_.next_;
    before_head_.next_ = to_delete->next_;
    delete to_delete;
}

ForwardList::~ForwardList() {
    while (before_head_.next_ != nullptr) {
        PopFront();
    }
}

ForwardList& ForwardList::operator=(const ForwardList& other) {
    if (this == &other) {
        return *this;
    }
    ForwardList temp(other);
    std::swap(before_head_.next_, temp.before_head_.next_);
    return *this;
}


void ForwardList::Remove(int32_t value) {
    Node* prev = &before_head_;

    while (prev->next_ != nullptr) {
        if (prev->next_->value_ == value) {
            Node* to_delete = prev->next_;
            prev->next_ = to_delete->next_;
            delete to_delete;
        } else {
            prev = prev->next_;
        }
    }
}

void ForwardList::Clear() {
    while (before_head_.next_ != nullptr) {
        PopFront();
    }
}

bool ForwardList::FindByValue(int32_t value) {
    for (Node* curr = before_head_.next_; curr != nullptr; curr = curr->next_) {
        if (curr->value_ == value) {
            return true;
        }
    }
    return false;
}

void ForwardList::Print(std::ostream& out) {
    for (Node* curr = before_head_.next_; curr != nullptr; curr = curr->next_) {
        out << curr->value_;
        if (curr->next_ != nullptr) {
            out << ' ';
        }
    }
}

int32_t ForwardList::Front() const {
    return before_head_.next_->value_;
}

size_t ForwardList::Size() const {
    size_t count = 0;
    for (Node* curr = before_head_.next_; curr != nullptr; curr = curr->next_) {
        ++count;
    }
    return count;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& /*other*/, ConstIterator first,
                              ConstIterator last) {
    Node* pos_node = pos.position_;
    Node* first_node = first.position_;
    Node* last_node = last.position_;

    if (first_node == last_node || first_node->next_ == last_node || pos_node == first_node) {
        return;
    }

    Node* before_last = first_node->next_;
    while (before_last->next_ != last_node) {
        before_last = before_last->next_;
    }

    Node* first_moved = first_node->next_;
    first_node->next_ = last_node;

    before_last->next_ = pos_node->next_;	
    pos_node->next_ = first_moved;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other) {
    if (this == &other || other.before_head_.next_ == nullptr) {
        return;
    }
    SpliceAfter(pos, other, other.cbefore_begin(), other.cend());
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& /*other*/, ConstIterator it) {
    Node* pos_node = pos.position_;
    Node* it_node = it.position_;
    Node* target = it_node->next_;

    if (target == nullptr || pos_node == it_node || pos_node == target) {
        return;
    }
    it_node->next_ = target->next_;
    target->next_ = pos_node->next_;
    pos_node->next_ = target;
}

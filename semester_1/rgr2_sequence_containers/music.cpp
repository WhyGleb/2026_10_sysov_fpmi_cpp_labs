#include "Track.h"
#include "music.h"
#include <iostream>
#include <vector>
#include <deque>
#include <list>
#include <algorithm>
#include <fstream>

using std::deque;
using std::string;
using std::vector;

void print(const vector<string>& singers, std::ostream& out) {
    for (std::size_t i = 0; i < singers.size(); i++) {
        if (i > 0) {
            out << ", ";
        }
        out << singers[i];
    }
}

void print(std::size_t duration, std::ostream& out) {
    std::size_t minutes = duration / 60;
    std::size_t seconds = duration % 60;
    out << minutes << ":";
    if (seconds < 10) {
        out << "0";
    }
    out << seconds;
}

void Music_Manager::Save_history(Track& s) {
    history_.push_front(s);
    K++;
    if (history_.size() > history_max_size_) {
        history_.pop_back();
    }
    if (K == log_value_history_) {
        std::ofstream fout("history.txt");
        K = 0;
        for (Track item : history_) {
            item.write(fout);
        }
    }
}

Track::Track(std::size_t dur, string t, vector<string> si) {
    this->id_ = this->counter_;
    this->duration_ = dur;
    this->title_ = t;
    this->singers_ = si;
    counter_++;
}
void Track::play() {
    std::cout << "playing ID:" << id_ << " " << title_ << " by ";
    print(singers_, std::cout);
    std::cout << " ";
    print(duration_, std::cout);
    std::cout << std::endl;
}
void Track::write(std::ofstream& fout) {
    fout << "played ID:" << id_ << " " << title_ << " by ";
    print(singers_, fout);
    fout << " ";
    print(duration_, fout);
    fout << std::endl;
}

Music_Manager::Music_Manager() : playlist_({}), queue_({}), history_({}), current_index_(0) {
}
void Music_Manager::Play_Next() {
    if (queue_.size() != 0) {
        queue_[0].play();
        Save_history(queue_[0]);
        queue_.pop_front();
        return;
    }

    if (current_index_ == playlist_.size()) {
        std::cout << "All tracks listened";
        return;
    }
    current_index_++;
    playlist_[current_index_ - 1].play();
    Save_history(playlist_[current_index_ - 1]);
}

void Music_Manager::Add_Track(std::size_t dur, string t, vector<string> si) {
    Track added(dur, t, si);
    this->playlist_.push_back(added);
}
void Music_Manager::Play_Track_N(std::size_t n) {
    if (playlist_.empty()) {
        std::cout << "playlist is empty";
        return;
    }
    if (n % playlist_.size() == 0) {
        current_index_ = playlist_.size();
        playlist_[current_index_ - 1].play();
        Save_history(playlist_[current_index_ - 1]);
        return;
    }
    current_index_ = n % playlist_.size();
    playlist_[current_index_ - 1].play();
    Save_history(playlist_[current_index_ - 1]);
}
void Music_Manager::Next_on_N(std::size_t n) {
    if (playlist_.empty()) {
        std::cout << "playlist is empty";
        return;
    }
    current_index_ = (current_index_ + n) % playlist_.size();
    if (current_index_ == 0) {
        playlist_[playlist_.size() - 1].play();
        Save_history(playlist_[playlist_.size() - 1]);
        current_index_ = playlist_.size();
        return;
    }
    playlist_[current_index_ - 1].play();
    Save_history(playlist_[current_index_ - 1]);
}
void Music_Manager::Behind_on_N(size_t n) {
    if (playlist_.empty()) {
        std::cout << "playlist is empty";
        return;
    }
    if (n < current_index_) {
        current_index_ = current_index_ - n;
        playlist_[current_index_ - 1].play();
        Save_history(playlist_[current_index_ - 1]);
        return;
    }
    size_t step = (n - current_index_) % playlist_.size();
    current_index_ = playlist_.size() - step;
    playlist_[current_index_ - 1].play();
    Save_history(playlist_[current_index_ - 1]);
}
void Music_Manager::Swap_tracks(size_t index1, size_t index2) {
    if (index1 > playlist_.size() || index2 > playlist_.size() || index1 == 0 || index2 == 0) {
        throw "invalid index";
    }
    std::swap(playlist_[index1 - 1], playlist_[index2 - 1]);
}
void Music_Manager::Add_to_Front_queue(size_t n) {
    if (playlist_.empty()) {
        std::cout << "playlist is empty";
        return;
    }
    if (n % playlist_.size() == 0) {
        queue_.push_front(playlist_[playlist_.size() - 1]);
        return;
    }
    queue_.push_front(playlist_[n % playlist_.size() - 1]);
}
void Music_Manager::Add_to_Front_queue(Track s) {
    queue_.push_front(s);
}

void Music_Manager::Add_to_Tail_queue(size_t n) {
    if (playlist_.empty()) {
        std::cout << "playlist is empty";
        return;
    }
    if (n % playlist_.size() == 0) {
        queue_.push_back(playlist_[playlist_.size() - 1]);
        return;
    }
    queue_.push_back(playlist_[n % playlist_.size() - 1]);
}
void Music_Manager::Add_to_Tail_queue(Track s) {
    queue_.push_back(s);
}
void Music_Manager::Delete_from_history(size_t id) {
    bool removed = false;
    for (auto it = history_.begin(); it != history_.end();) {
        if (it->id_ == id) {
            it = history_.erase(it);
            removed = true;
        } else {
            ++it;
        }
    }

    if (removed) {
        std::ofstream fout("history.txt");
        for (Track item : history_) {
            item.write(fout);
        }
    }
}

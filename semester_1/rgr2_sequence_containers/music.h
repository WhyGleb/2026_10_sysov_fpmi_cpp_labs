#pragma once
#include <list>
#include <deque>
#include <vector>
#include <string>
#include "Track.h"
using std::deque;
using std::list;

class Music_Manager {
private:
    vector<Track> playlist_;
    deque<Track> queue_;
    list<Track> history_;
    std::size_t current_index_;
    static const size_t history_max_size_ = 10;
    static const size_t log_value_history_ = 5;
    size_t K = 0;

public:
    Music_Manager();
    void Play_Next();
    void Add_Track(std::size_t dur, string t, vector<string> si);
    void Play_Track_N(std::size_t n);
    void Next_on_N(std::size_t n);
    void Behind_on_N(size_t n);
    void Swap_tracks(size_t id1, size_t id2);
    void Add_to_Front_queue(size_t n);
    void Add_to_Front_queue(Track s);
    void Add_to_Tail_queue(size_t n);
    void Add_to_Tail_queue(Track s);
    void Save_history(Track& s);
    void Delete_from_history(size_t id);
};
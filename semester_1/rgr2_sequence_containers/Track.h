#pragma once
#include <vector>
#include <string>
#include <iostream>
#include <fstream>

using std::string;
using std::vector;
class Track {
private:
    string title_;
    vector<string> singers_;
    std::size_t id_;
    std::size_t duration_;
    inline static size_t counter_ = 0;

public:
    friend class Music_Manager;
    Track(std::size_t dur, string t, vector<string> si);
    void play();
    void write(std::ofstream& fout);
};
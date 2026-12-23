#include <array>
#include <cassert>
#include <cctype>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

enum class Direction { Horizontal, Vertical };

class Board {
public:
    static constexpr int kSize = 15;

    void load_dictionary(const std::unordered_set<std::string>& words) {
        dictionary_.clear();
        for (const auto& word : words) {
            dictionary_.insert(normalize(word));
        }
    }

    bool load_dictionary_file(const std::string& path) {
        std::ifstream in(path);
        if (!in) {
            return false;
        }
        dictionary_.clear();
        std::string line;
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (!line.empty()) {
                dictionary_.insert(normalize(line));
            }
        }
        return true;
    }

    bool has_dictionary() const { return !dictionary_.empty(); }

    // Places a word and returns the number of newly occupied cells.
    // Returns -1 and leaves the board unchanged if the play is illegal.
    int place(int row, int col, const std::string& word,
              Direction direction = Direction::Horizontal) {
        const std::string letters = normalize(word);
        if (letters.empty() || row < 0 || row >= kSize || col < 0 || col >= kSize) {
            return -1;
        }

        const int dr = direction == Direction::Vertical ? 1 : 0;
        const int dc = direction == Direction::Horizontal ? 1 : 0;
        const int end_row = row + dr * static_cast<int>(letters.size() - 1);
        const int end_col = col + dc * static_cast<int>(letters.size() - 1);
        if (end_row >= kSize || end_col >= kSize) {
            return -1;
        }

        for (size_t i = 0; i < letters.size(); ++i) {
            const char existing = cells_[row + dr * static_cast<int>(i)]
                                        [col + dc * static_cast<int>(i)];
            if (existing && existing != letters[i]) {
                return -1;
            }
        }

        const auto backup = cells_;
        int placed = 0;
        std::vector<std::pair<int, int>> new_cells;
        for (size_t i = 0; i < letters.size(); ++i) {
            const int r = row + dr * static_cast<int>(i);
            const int c = col + dc * static_cast<int>(i);
            if (!cells_[r][c]) {
                cells_[r][c] = letters[i];
                new_cells.push_back({r, c});
                ++placed;
            }
        }

        if (!play_is_valid(row, col, direction, new_cells)) {
            cells_ = backup;
            return -1;
        }
        return placed;
    }

    char at(int row, int col) const { return cells_[row][col]; }

private:
    std::array<std::array<char, kSize>, kSize> cells_{};
    std::unordered_set<std::string> dictionary_;

    static std::string normalize(const std::string& word) {
        std::string out;
        out.reserve(word.size());
        for (unsigned char ch : word) {
            out.push_back(static_cast<char>(std::toupper(ch)));
        }
        return out;
    }

    bool in_bounds(int row, int col) const {
        return row >= 0 && row < kSize && col >= 0 && col < kSize;
    }

    std::string run_through(int row, int col, Direction direction) const {
        const int dr = direction == Direction::Vertical ? 1 : 0;
        const int dc = direction == Direction::Horizontal ? 1 : 0;
        int r = row;
        int c = col;
        while (in_bounds(r - dr, c - dc) && cells_[r - dr][c - dc]) {
            r -= dr;
            c -= dc;
        }
        std::string word;
        while (in_bounds(r, c) && cells_[r][c]) {
            word.push_back(cells_[r][c]);
            r += dr;
            c += dc;
        }
        return word;
    }

    bool word_allowed(const std::string& word) const {
        if (word.size() < 2) {
            return true;
        }
        if (!has_dictionary()) {
            return true;
        }
        return dictionary_.count(word) > 0;
    }

    bool play_is_valid(int row, int col, Direction direction,
                       const std::vector<std::pair<int, int>>& new_cells) const {
        const std::string main_word = run_through(row, col, direction);
        if (!word_allowed(main_word)) {
            return false;
        }

        const Direction cross = direction == Direction::Horizontal
                                    ? Direction::Vertical
                                    : Direction::Horizontal;
        for (const auto& cell : new_cells) {
            const std::string cross_word = run_through(cell.first, cell.second, cross);
            if (!word_allowed(cross_word)) {
                return false;
            }
        }
        return true;
    }
};

static void test_bounds_and_collisions() {
    Board board;
    assert(board.place(0, 0, "HELLO") == 5);
    assert(board.place(0, 0, "HELP") == -1);
    assert(board.place(0, 14, "AB") == -1);
    assert(board.place(0, 0, "HELLO") == 0);
    assert(board.place(0, 1, "WORLD", Direction::Vertical) == -1);
}

static void test_vertical_placement() {
    Board board;
    assert(board.place(0, 0, "HELLO", Direction::Vertical) == 5);
    assert(board.at(0, 0) == 'H');
    assert(board.at(4, 0) == 'O');
    assert(board.place(14, 0, "AB", Direction::Vertical) == -1);
    assert(board.place(0, 0, "HELP", Direction::Vertical) == -1);
    assert(board.place(0, 0, "HELLO", Direction::Vertical) == 0);
}

static void test_cross_words_with_dictionary() {
    Board board;
    board.load_dictionary({"HELLO", "EL"});

    assert(board.place(0, 0, "HELLO") == 5);
    // Vertical EL uses the E already on the board and is in the dictionary.
    assert(board.place(0, 1, "EL", Direction::Vertical) == 1);
    assert(board.at(1, 1) == 'L');

    // CAT under HELLO forms the cross words HC, EA, and LT.
    Board with_cross_words;
    with_cross_words.load_dictionary({"HELLO", "CAT", "HC", "EA", "LT"});
    assert(with_cross_words.place(0, 0, "HELLO") == 5);
    assert(with_cross_words.place(1, 0, "CAT") == 3);

    Board strict;
    strict.load_dictionary({"HELLO", "CAT"});
    assert(strict.place(0, 0, "HELLO") == 5);
    assert(strict.place(1, 0, "CAT") == -1);
    assert(strict.at(1, 0) == 0);

    // Unknown main word is rejected when a dictionary is loaded.
    Board unknown;
    unknown.load_dictionary({"HELLO"});
    assert(unknown.place(0, 0, "ZZZZ") == -1);
}

static void test_dictionary_file() {
    Board board;
    assert(board.load_dictionary_file("words.txt"));
    assert(board.has_dictionary());
    assert(board.place(7, 7, "HELLO") == 5);
    assert(board.place(7, 7, "WORLD") == -1);
}

int main() {
    test_bounds_and_collisions();
    test_vertical_placement();
    test_cross_words_with_dictionary();
    test_dictionary_file();
    std::cout << "Board tests passed\n";
    return 0;
}

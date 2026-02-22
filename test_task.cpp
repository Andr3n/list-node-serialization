#include <string>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>
#include <unordered_map>
#include <stdexcept>

struct ListNode { // ListNode модифицировать нельзя
    ListNode* prev = nullptr; // указатель на предыдущий элемент или
    ListNode* next = nullptr;
    ListNode* rand = nullptr; // указатель на произвольный элемент
    std::string data; // произвольные пользовательские данные
};

struct ParsedInput {
    std::vector<std::string> data;
    std::vector<int> rand_idx;
};

std::string trim_ascii(std::string s) {
    const char* whitespace = " \t\n\r\f\v";
    s.erase(s.find_last_not_of(whitespace) + 1);
    s.erase(0, s.find_first_not_of(whitespace));
    return s;
}

static std::pair<std::string, int> parse_line(const std::string& raw_line) {
    std::string error_message;

    const size_t pos = raw_line.rfind(';');

    if (pos == std::string::npos) {
        error_message = "Failed to parse: line '" + raw_line + "' has no ';'";
        throw std::runtime_error(error_message);
    }

    std::string data = raw_line.substr(0, pos);
    std::string index_string = trim_ascii(raw_line.substr(pos + 1));

    int index{};

    try {
        index = std::stoi(index_string);
    } catch (const std::exception&) {
        error_message = "Failed to parse index from index line '" + index_string + "' is not a number\n";
        throw std::runtime_error(error_message);
    }

    return {data, index};
}

static ParsedInput parse_file_input(const std::string& input_path, int parse_mode = 0) {
    const std::filesystem::path path_in = input_path;
    std::string error_message;
    ParsedInput parsed_input;

    // text file
    switch (parse_mode) {
        case 0: {
            std::fstream file_in(path_in);

            if (!file_in) {
                error_message = "Cannot open file: " + input_path;
                throw std::runtime_error(error_message);
            }

            std::string line{};
            while (std::getline(file_in, line)) {
                auto pair = parse_line(line);
                parsed_input.data.emplace_back(pair.first);
                parsed_input.rand_idx.emplace_back(pair.second);
            }

            return parsed_input;
        }
            
        case 1: {
            std::ifstream file_in(input_path, std::ios::binary);
            if (!file_in) {
                error_message = "Cannot open binary file: " + input_path;
                throw std::runtime_error(error_message);
            }

            size_t n = 0;
            file_in.read((char*)&n, sizeof(n));

            parsed_input.data.resize(n);
            parsed_input.rand_idx.resize(n);

            std::cout << "List size is: " << n << "\n";

            for (size_t i = 0; i < n; ++i) {
                size_t data_len = 0;
                file_in.read((char*)&data_len, sizeof(data_len));

                parsed_input.data[i].resize(data_len);
                file_in.read(&parsed_input.data[i][0], data_len);

                file_in.read((char*)&parsed_input.rand_idx[i], sizeof(int));
            }
            return parsed_input;  
        }

        default:
            throw std::runtime_error("Wrong parse mode");
    };
}

static std::vector<ListNode> build_node_list(const ParsedInput& parsed_input) {
    const size_t n = parsed_input.data.size();

    std::vector<ListNode> nodes(n);

    for (size_t i = 0; i < n; ++i) {
        nodes[i].data = parsed_input.data[i];
    }

    for (size_t i = 0; i < n; ++i) {
        nodes[i].prev = (i == 0) ? nullptr : &nodes[i - 1];
        nodes[i].next = (i + 1 == n) ? nullptr : &nodes[i + 1];
    }

    for (size_t i = 0; i < n; ++i) {
        int rand_index = parsed_input.rand_idx[i];

        if (rand_index == -1)  {
            nodes[i].rand = nullptr;
            continue;
        } else if (rand_index < 0 || rand_index >= n) {
            std::string error_message = "Index error - wrong index for node - " + std::to_string(rand_index);
            throw std::runtime_error(error_message);
        }

        nodes[i].rand = &nodes[rand_index];
    }

    return nodes;
}

static void verify_round_trip(const ParsedInput& expected, const ParsedInput& actual) {
    if (expected.data.size() != actual.data.size()) {
        throw std::runtime_error("Round-trip failed: node count mismatch");
    }

    const size_t n = expected.data.size();
    for (size_t i = 0; i < n; ++i) {
        if (expected.data[i] != actual.data[i] || expected.rand_idx[i] != actual.rand_idx[i]) {
            throw std::runtime_error("Round-trip failed at node index " + std::to_string(i));
        }
    }
}

void serialize_to_binary(const std::vector<ListNode>& nodes, const std::string& output_path) {
    std::ofstream file_out(output_path, std::ios::binary);
    std::unordered_map<const ListNode*, int> node_to_index;

    const size_t n = nodes.size();

    for (size_t i = 0; i < n; ++i) {
        node_to_index[&nodes[i]] = i;
    }

    file_out.write((char*)&n, sizeof(n));

    for (size_t i = 0; i < n; ++i) {
        size_t data_len = nodes[i].data.size();
        file_out.write((char*)&data_len, sizeof(data_len));
        file_out.write(nodes[i].data.c_str(), data_len);

        int idx = -1;
        if (nodes[i].rand != nullptr) idx = node_to_index[nodes[i].rand];
        file_out.write((char*)&idx, sizeof(idx));
    }
}

ParsedInput deserialize_from_binary(const std::string& binary_path) {
    return parse_file_input(binary_path, 1);
}

int main() {
    const std::string input_path = "inlet.in";
    const std::string output_path = "outlet.out";

    try {
        ParsedInput parsed_input = parse_file_input(input_path);
        std::vector<ListNode> nodes = build_node_list(parsed_input);
        serialize_to_binary(nodes, output_path);
        ParsedInput restored_input = deserialize_from_binary(output_path);
        verify_round_trip(parsed_input, restored_input);
        std::cout << "Round-trip check: Passed\n";
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }

    return 0;
}

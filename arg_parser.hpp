#ifndef PCC_SEMESTRALKA_ARG_PARSER_HPP
#define PCC_SEMESTRALKA_ARG_PARSER_HPP

#include <string>

struct game_config {
    int initial_lives{3};
    float speed_multiplier{1.0f};
    bool help_requested{false};
};

class arg_parser {
public:
    static game_config parse(int argc, char* argv[]);
    static void print_help(const std::string& program_name);

private:
    static int parse_int(const std::string& value, const std::string& flag_name);
    static float parse_float(const std::string& value, const std::string& flag_name);
};

#endif
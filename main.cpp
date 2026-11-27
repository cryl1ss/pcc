#include "game_engine.hpp"
#include <iostream>
#include <stdexcept>
#include "arg_parser.hpp"

int main(int argc, char *argv[]) {
    try {
        game_config config = arg_parser::parse(argc, argv);

        if (config.help_requested) {
            arg_parser::print_help(argv[0]);
            return 0;
        }
        game_engine engine(config);
        engine.run();
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Chyba: " << e.what() << "\n";
        return 1;
    }
}

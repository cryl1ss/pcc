#include <iostream>
#include <stdexcept>
#include "arg_parser.hpp"

int arg_parser::parse_int(const std::string& value, const std::string& flag_name) {
    try {
        std::size_t pos = 0;
        int result = std::stoi(value, &pos);
        if (pos != value.size()) {
            throw std::invalid_argument("neplatny format cisla");
        }
        return result;
    } catch (const std::exception&) {
        throw std::invalid_argument("Argument " + flag_name + " vyzaduje cele cislo (zadano: '" + value + "').");
    }
}

float arg_parser::parse_float(const std::string& value, const std::string& flag_name) {
    try {
        std::size_t pos = 0;
        float result = std::stof(value, &pos);
        if (pos != value.size()) {
            throw std::invalid_argument("neplatny format cisla");
        }
        return result;
    } catch (const std::exception&) {
        throw std::invalid_argument("Argument " + flag_name + " vyzaduje desetinne cislo (zadano: '" + value + "').");
    }
}

game_config arg_parser::parse(int argc, char* argv[]) {
    game_config config;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "--help") {
            config.help_requested = true;
            return config;
        } else if (arg == "--lives") {
            if (i + 1 >= argc) {
                throw std::invalid_argument("Chybi hodnota pro prepinac " + arg + ".");
            }
            int lives = parse_int(argv[++i], arg);
            if (lives < 1 || lives > 20) {
                throw std::invalid_argument("Pocet zivotu musi byt v rozmezi 1 az 20.");
            }
            config.initial_lives = lives;
        } else if (arg == "--speed") {
            if (i + 1 >= argc) {
                throw std::invalid_argument("Chybi hodnota pro prepinac " + arg + ".");
            }
            float speed = parse_float(argv[++i], arg);
            if (speed < 0.2f || speed > 5.0f) {
                throw std::invalid_argument("Nasobic rychlosti musi byt v rozmezi 0.2 az 5.0.");
            }
            config.speed_multiplier = speed;
        } else {
            throw std::invalid_argument("Neznamy argument: '" + arg + "'.");
        }
    }

    return config;
}

void arg_parser::print_help(const std::string& program_name) {
    std::cout << "Napoveda\n\n"
              << "Prepinace:\n"
              << "  --help          Zobrazi tuto napovedu\n"
              << "  --lives <cele cislo>     Nastavi pocatecni pocet zivotu (1-20, vychozi: 3)\n"
              << "  --speed <float>     Nastavi nasobic rychlosti prekazek (0.2-5.0, vychozi: 1.0)\n\n"
              << "Ovladani:\n"
              << "  W/A/S/D nebo Sipky  Pohyb\n"
              << "  R                   Restart hry na obrazovce Game Over\n"
              << "  Q / ESC             Ukonceni hry\n";
}
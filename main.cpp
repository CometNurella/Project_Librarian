#include<dpp/dpp.h>
#include<libenvpp/env.hpp>

#include<iostream>

using namespace std;


const string getToken() {  
    auto config = env::prefix("DISCORD");

    const auto token_id = config.register_required_variable<string>("BOT_TOKEN");

    const auto parsed = config.parse_and_validate();

    if (!parsed.ok()) {
    throw std::runtime_error(parsed.error_message());
    }
    return parsed.get(token_id);
}

int main() {
    string BOT_TOKEN;
    try {
        BOT_TOKEN = getToken();
    }
    catch (const exception& e) {
        cerr << "\nERROR: " << e.what() << "\n";
        return EXIT_FAILURE;
    }

    dpp::cluster bot(BOT_TOKEN);
    bot.on_log(dpp::utility::cout_logger());


    bot.on_slashcommand([](const dpp::slashcommand_t& event) {
        if (event.command.get_command_name() == "ping") {
            event.reply("Pong!");
        }
        });

    bot.on_ready([&bot](const dpp::ready_t& event) {
        if (dpp::run_once<struct register_bot_commands>()) {
            bot.global_command_create(dpp::slashcommand("ping", "Ping pong!", bot.me.id));
        }
        });

    bot.start(dpp::st_wait);
}
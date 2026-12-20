#include "cli/cli.hpp"
#include "core/app.hpp"
#include "config/config.hpp"

int main(int argc, char** argv) {
	if (argc > 1) {
		return run_cli(argc, argv);
	}
	Config config;
	AppState state(config);
	return run_application(argc, argv, state, config);
}

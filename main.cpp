#include <filesystem>

#include "logging/FileLogger.h"
#include "ui/ConfigurableStyle.h"
#include "ui/MainMenu.h"
#include "ui/StyledRenderer.h"

int main(int argc, char* argv[]) {
    const auto executable = argc > 0 ? std::filesystem::absolute(argv[0]).parent_path()
                                     : std::filesystem::current_path();
    FileLogger<false> logger(executable);
    StyledRenderer<ConfigurableStyle> renderer{ConfigurableStyle(executable / "visual.txt")};
    MainMenu menu(executable, renderer, logger);
    menu.Run();
}

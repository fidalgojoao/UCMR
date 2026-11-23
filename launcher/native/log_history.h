// log_history.h - the earlier runs' logs stay: before a run starts a log afresh, keep_log_history moves it to
// <name>.1<ext> (the last run), <name>.1 to <name>.2 and so on, up to LOG_HISTORY files; the oldest goes. Used by the
// launcher (the imports' output logs) and both importers (U3 _recipe/log.txt, U2 import.log), so a log never grows
// forever and the last runs can still be read.
#pragma once
#include <filesystem>
#include <string>
#include <system_error>

constexpr int LOG_HISTORY = 5;

inline void keep_log_history(const std::filesystem::path &log) {
    namespace fs = std::filesystem;
    std::error_code ec;
    if (!fs::is_regular_file(log, ec)) return;
    const auto nth = [&](int n) {
        return log.parent_path() / (log.stem().wstring() + L"." + std::to_wstring(n) + log.extension().wstring());
    };
    fs::remove(nth(LOG_HISTORY), ec);
    for (int n = LOG_HISTORY - 1; n >= 1; --n)
        if (fs::exists(nth(n), ec)) fs::rename(nth(n), nth(n + 1), ec);
    fs::rename(log, nth(1), ec);   // a log another program holds open stays where it is (and is overwritten as before)
}

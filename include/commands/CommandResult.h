#pragma once

enum class CommandResult {
    Success,
    AbilityNotFound,
    Overloaded,
    InvalidTarget,
    ActionFailed,
    Cancelled,
    ReturnToMenu
};

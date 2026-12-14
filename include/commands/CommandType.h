#pragma once

enum class CommandType {
    MoveUp,
    MoveDown,
    MoveLeft,
    MoveRight,
    AreaDamage,
    RangedStrike,
    Heal,
    Teleport,
    SwitchView,
    Save,
    Load,
    Quit,
    Unknown
};

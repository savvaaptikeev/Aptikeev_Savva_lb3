#include "abilities/Ability.h"

#include "abilities/AbilityContext.h"
#include "abilities/AbilityRequest.h"

void Ability::LogUse(const AbilityRequest& request, LogLevel level, std::string_view reason) const {
    request.GetContext().LogAbility(request.GetCaster(), level, GetName(), request.GetTarget(), reason);
}

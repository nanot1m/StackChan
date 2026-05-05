/*
 * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <mooncake.h>
#include <cstdint>

class AppCustomAvatar : public mooncake::AppAbility {
public:
    AppCustomAvatar();

    void onCreate() override;
    void onOpen() override;
    void onRunning() override;
    void onClose() override;

private:
    uint32_t _next_reaction_tick = 0;

    void schedule_next_reaction(uint32_t from_tick);
    void trigger_idle_reaction();
};

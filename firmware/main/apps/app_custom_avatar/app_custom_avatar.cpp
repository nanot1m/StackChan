/*
 * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
 *
 * SPDX-License-Identifier: MIT
 */
#include "app_custom_avatar.h"
#include <apps/common/common.h>
#include <assets/assets.h>
#include <esp_random.h>
#include <hal/hal.h>
#include <mooncake_log.h>
#include <smooth_lvgl.hpp>
#include <stackchan/avatar/avatar.h>
#include <stackchan/stackchan.h>
#include <memory>

using namespace stackchan;

AppCustomAvatar::AppCustomAvatar()
{
    setAppInfo().name = "OUR.AVATAR";
    static auto icon  = assets::get_image("icon_sentinel.bin");
    setAppInfo().icon = (void*)&icon;

    static uint32_t theme_color = 0x33CC99;
    setAppInfo().userData       = (void*)&theme_color;
}

void AppCustomAvatar::onCreate()
{
    mclog::tagInfo(getAppInfo().name, "on create");
}

void AppCustomAvatar::onOpen()
{
    mclog::tagInfo(getAppInfo().name, "on open");

    LvglLockGuard lock;

    auto avatar            = std::make_unique<avatar::DefaultAvatar>();
    avatar->primaryColor   = lv_color_hex(0xF6F6F2);
    avatar->secondaryColor = lv_color_hex(0x050505);
    avatar->init(lv_screen_active());
    avatar->setSpeech("Local avatar mode");

    GetStackChan().attachAvatar(std::move(avatar));
    GetStackChan().clearModifiers();
    GetStackChan().addModifier(std::make_unique<BlinkModifier>());
    GetStackChan().addModifier(std::make_unique<BreathModifier>());
    GetStackChan().addModifier(std::make_unique<IdleExpressionModifier>(1800, 4200));
    GetStackChan().addModifier(std::make_unique<IdleMotionModifier>(3500, 9000));

    view::create_home_indicator([&]() { close(); }, 0x33CC99, 0x0B2A20);
    view::create_status_bar(0x33CC99, 0x0B2A20);

    schedule_next_reaction(GetHAL().millis());
}

void AppCustomAvatar::onRunning()
{
    LvglLockGuard lock;

    auto now = GetHAL().millis();
    if (now >= _next_reaction_tick) {
        trigger_idle_reaction();
        schedule_next_reaction(now);
    }

    GetStackChan().update();
    view::update_home_indicator();
    view::update_status_bar();
}

void AppCustomAvatar::onClose()
{
    mclog::tagInfo(getAppInfo().name, "on close");

    LvglLockGuard lock;
    GetStackChan().clearModifiers();
    GetStackChan().resetAvatar();
    view::destroy_home_indicator();
    view::destroy_status_bar();
}

void AppCustomAvatar::schedule_next_reaction(uint32_t from_tick)
{
    _next_reaction_tick = from_tick + 6000 + (esp_random() % 8000);
}

void AppCustomAvatar::trigger_idle_reaction()
{
    auto& stackchan = GetStackChan();
    if (!stackchan.hasAvatar()) {
        return;
    }

    switch (esp_random() % 4) {
        case 0:
            stackchan.addModifier(std::make_unique<TimedSpeechModifier>("...", 1800));
            break;
        case 1:
            stackchan.addModifier(std::make_unique<TimedEmotionModifier>(avatar::Emotion::Happy, 1800));
            break;
        case 2:
            stackchan.addModifier(std::make_unique<TimedEmotionModifier>(avatar::Emotion::Sleepy, 1800));
            break;
        default:
            stackchan.addModifier(std::make_unique<SpeakingModifier>(1200));
            break;
    }
}

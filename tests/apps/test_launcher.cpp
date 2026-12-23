// SPDX-FileCopyrightText: 2026 Maximilian Kenfenheuer
// SPDX-License-Identifier: Apache-2.0

#include <deskland/auth/credential_store.hpp>
#include <deskland/auth/ntlm.hpp>

#include "agent_token.hpp"
#include "enrol.hpp"
#include "headless.hpp"
#include "launcher.hpp"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <filesystem>
#include <unistd.h>

using deskland::daemon::Account;
using deskland::daemon::AgentLaunch;
using deskland::daemon::DesktopKind;

namespace {

bool contains(const std::vector<std::string>& list, const std::string& item)
{
    return std::ranges::find(list, item) != list.end();
}

}  // namespace

TEST_CASE("Launcher: the agent's command line")
{
    AgentLaunch launch;
    launch.agent = "/usr/bin/deskland-agent";
    launch.socket = "/run/deskland/agent.sock";
    launch.session_id = 12;
    launch.desktop = DesktopKind::plasma;
    launch.log_level = "debug";
    const std::vector<std::string> expected{"/usr/bin/deskland-agent",
                                            "--socket",
                                            "/run/deskland/agent.sock",
                                            "--session-id",
                                            "12",
                                            "--desktop",
                                            "plasma",
                                            "--log-level",
                                            "debug",
                                            "--token-fd",
                                            "3"};
    CHECK(deskland::daemon::agent_arguments(launch) == expected);

    // Through a service manager: the token is in the environment; attached; cage's application after --.
    launch.token_on_fd = false;
    launch.attach = true;
    launch.desktop = DesktopKind::cage;
    launch.cage_command = {"firefox", "--kiosk", "https://example.org"};
    const auto args = deskland::daemon::agent_arguments(launch);
    CHECK_FALSE(contains(args, "--token-fd"));
    CHECK(contains(args, "--attach"));
    const auto dashes = std::ranges::find(args, std::string("--"));
    REQUIRE(dashes != args.end());
    CHECK(std::vector<std::string>(dashes + 1, args.end()) == launch.cage_command);
    // Only cage takes a command.
    launch.desktop = DesktopKind::sway;
    CHECK_FALSE(contains(deskland::daemon::agent_arguments(launch), "--"));
}

TEST_CASE("Launcher: PAM variables and the agent's environment")
{
    CHECK(deskland::daemon::pam_session_variables(DesktopKind::plasma) ==
          std::vector<std::string>{"XDG_SESSION_TYPE=wayland", "XDG_SESSION_CLASS=user", "XDG_SESSION_DESKTOP=KDE"});
    CHECK(deskland::daemon::session_desktop_name(DesktopKind::labwc) == "labwc");

    const Account alice{"alice", 1001, 1001, "/home/alice", "/bin/bash"};
    const std::vector<std::string> pam{"XDG_RUNTIME_DIR=/run/user/1001",
                                       "XDG_SESSION_ID=42",
                                       "LANG=de_DE.UTF-8",
                                       "HOME=/srv/alice",
                                       "DESKLAND_AGENT_TOKEN=00",
                                       "garbage"};
    const auto env = deskland::daemon::agent_environment(pam, alice, DesktopKind::sway);
    CHECK(contains(env, "XDG_RUNTIME_DIR=/run/user/1001"));
    CHECK(contains(env, "XDG_SESSION_ID=42"));
    CHECK(contains(env, "LANG=de_DE.UTF-8"));
    CHECK(contains(env, "HOME=/srv/alice"));  // PAM's value wins
    CHECK_FALSE(contains(env, "HOME=/home/alice"));
    CHECK(contains(env, "USER=alice"));
    CHECK(contains(env, "LOGNAME=alice"));
    CHECK(contains(env, "SHELL=/bin/bash"));
    CHECK(contains(env, "XDG_SESSION_TYPE=wayland"));
    CHECK(contains(env, "XDG_SESSION_CLASS=user"));
    CHECK(contains(env, "XDG_SESSION_DESKTOP=sway"));
    CHECK(contains(env, "XDG_CURRENT_DESKTOP=sway"));
    CHECK(contains(env, "DBUS_SESSION_BUS_ADDRESS=unix:path=/run/user/1001/bus"));
    CHECK(std::ranges::none_of(env, [](const std::string& e) { return e.starts_with("DESKLAND_AGENT_TOKEN"); }));
    CHECK_FALSE(contains(env, "garbage"));
    CHECK(std::ranges::count_if(env, [](const std::string& e) { return e.starts_with("PATH="); }) == 1);

    // Without PAM's runtime directory there is no bus to name.
    const auto bare = deskland::daemon::agent_environment({}, alice, DesktopKind::test);
    CHECK(std::ranges::none_of(bare, [](const std::string& e) { return e.starts_with("DBUS_SESSION_BUS_ADDRESS"); }));
}

TEST_CASE("Launcher: the remote host for PAM_RHOST")
{
    CHECK(deskland::daemon::remote_host("192.0.2.7:51234") == "192.0.2.7");
    CHECK(deskland::daemon::remote_host("[2001:db8::1]:3389") == "2001:db8::1");
    CHECK(deskland::daemon::remote_host("unknown peer") == "unknown peer");
}

TEST_CASE("Agent token as hex")
{
    deskland::server::broker::Token token{};
    for (std::size_t i = 0; i < token.size(); ++i) {
        token.at(i) = static_cast<std::byte>(i * 7);
    }
    const auto text = deskland::app::token_to_hex(token);
    CHECK(text.size() == 64);
    CHECK(text.starts_with("00070e15"));
    CHECK(deskland::app::token_from_hex(text) == token);
    CHECK_FALSE(deskland::app::token_from_hex(text.substr(1)).has_value());
    CHECK_FALSE(deskland::app::token_from_hex("zz" + text.substr(2)).has_value());
    CHECK_FALSE(deskland::app::token_from_hex("0A" + text.substr(2)).has_value());  // lower case only
}

TEST_CASE("Headless dispatcher: names, and backends this build lacks fail cleanly")
{
    using deskland::app::HeadlessKind;
    for (const auto kind :
         {HeadlessKind::gnome, HeadlessKind::plasma, HeadlessKind::sway, HeadlessKind::labwc, HeadlessKind::cage}) {
        CHECK(deskland::app::parse_headless_kind(deskland::app::to_string(kind)) == kind);
    }
    CHECK_FALSE(deskland::app::parse_headless_kind("kde").has_value());

    deskland::app::HeadlessOptions options;
    options.kind = HeadlessKind::cage;
    const auto cage = deskland::app::start_headless_desktop(options);
    REQUIRE_FALSE(cage.has_value());
    CHECK(cage.error().code == deskland::Errc::invalid_value);  // no application to run
    for (const auto kind : {HeadlessKind::gnome, HeadlessKind::plasma, HeadlessKind::sway}) {
        if (deskland::app::headless_backend_built(kind)) {
            continue;  // a real compositor would start; not here
        }
        options.kind = kind;
        const auto desktop = deskland::app::start_headless_desktop(options);
        REQUIRE_FALSE(desktop.has_value());
        CHECK(desktop.error().code == deskland::Errc::unsupported);
    }
}

TEST_CASE("Self-enrolment stores the caller's own account")
{
    const auto dir = std::filesystem::temp_directory_path() / ("deskland-enrol-" + std::to_string(::getpid()));
    std::filesystem::remove_all(dir);
    const auto path = dir / "users";
    REQUIRE(deskland::daemon::store_enrolment(path, "alice", "", "Secret1!").has_value());
    REQUIRE(deskland::daemon::store_enrolment(path, "bob", "CORP", "Other2?").has_value());
    // A second enrolment changes the password.
    REQUIRE(deskland::daemon::store_enrolment(path, "alice", "", "Newer3#").has_value());

    const auto store = deskland::auth::CredentialStore::load(path);
    REQUIRE(store.has_value());
    CHECK(store->entries().size() == 2);
    const auto* alice = store->find("alice", "WHATEVER");
    REQUIRE(alice != nullptr);
    CHECK(alice->account() == "alice");
    CHECK(alice->local_account == "alice");
    CHECK(alice->hash == deskland::auth::ntlm::nt_hash("Newer3#"));
    const auto* bob = store->find("bob", "corp");
    REQUIRE(bob != nullptr);
    CHECK(bob->hash == deskland::auth::ntlm::nt_hash("Other2?"));
    CHECK((std::filesystem::status(path).permissions() & std::filesystem::perms::group_all) ==
          std::filesystem::perms::none);

    CHECK_FALSE(deskland::daemon::store_enrolment(path, "eve:root", "", "x").has_value());
    CHECK_FALSE(deskland::daemon::store_enrolment(path, "eve", "", "").has_value());
    CHECK_FALSE(deskland::daemon::store_enrolment(path, "-eve", "", "x").has_value());
    std::filesystem::remove_all(dir);
}

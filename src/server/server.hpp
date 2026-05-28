/*
 * Mispot
 * Copyright (C) Nathan Melegari
 *
 * Licensed under the GNU AGPLv3.
 * See the LICENSE file for more information.
 */

#pragma once

#include <cstddef>
#include <filesystem>

#define SERVER_MSGLOG "server: "
#define SERVER_MSGLOG_ERROR "\033[31;1mserver\033[0m: "


class ServerManager {

	private:
		std::filesystem::path root;
		int fd;
	public:
		int server_host();
		bool read_client_command(const char *str, int fd);
};

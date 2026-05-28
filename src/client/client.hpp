/*
 * Mispot
 * Copyright (C) Nathan Melegari
 *
 * Licensed under the GNU AGPLv3.
 * See the LICENSE file for more information.
 */

#pragma once

#include <cstddef>

class ClientManager {

	private:
		int fd;
	
	public:
		int client_req(const char *ip, const char *command);
		void read_command(int fd, const char *str);
};

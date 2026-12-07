#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

#include <string>

#include "system_profile.h"

static void make_directory(const std::string &path)
{
	if (mkdir(path.c_str(), 0700) && errno != EEXIST)
	{
		perror(path.c_str());
		exit(1);
	}
}

static void write_text(const std::string &path, const char *value)
{
	FILE *file = fopen(path.c_str(), "w");
	assert(file);
	fputs(value, file);
	fclose(file);
}

static void remove_device(const std::string &directory)
{
	unlink((directory + "/idVendor").c_str());
	unlink((directory + "/idProduct").c_str());
	rmdir(directory.c_str());
}

int main()
{
	char root[] = "/tmp/mister-system-profile-XXXXXX";
	assert(mkdtemp(root));
	std::string device1 = std::string(root) + "/1-1";
	make_directory(device1);
	write_text(device1 + "/idVendor", "16D0\n");
	write_text(device1 + "/idProduct", "14F7\n");
	std::string device2 = std::string(root) + "/1-2";
	make_directory(device2);
	write_text(device2 + "/idVendor", "1209\n");
	write_text(device2 + "/idProduct", "ABCD\n");
	setenv("MISTER_USB_SYSFS_ROOT", root, 1);

	assert(system_profile_hardware_present(0x16d0, 0x14f7));
	assert(system_profile_hardware_present(0x1209, 0xabcd));
	assert(!system_profile_hardware_present(0x16d0, 0x1460));
	assert(!system_profile_hardware_present(0, 0x14f7));
	assert(!system_profile_hardware_present(0x16d0, 0));

	uint16_t vid = 0;
	uint16_t pid = 0;
	assert(system_profile_parse_usb_section("16d0:14f7", &vid, &pid));
	assert(vid == 0x16d0 && pid == 0x14f7);
	assert(system_profile_parse_usb_section("16D0:14F7", &vid, &pid));
	assert(vid == 0x16d0 && pid == 0x14f7);
	assert(system_profile_parse_usb_section("0x16d0:0x14f7", &vid, &pid));
	assert(vid == 0x16d0 && pid == 0x14f7);
	assert(system_profile_parse_usb_section("0X0483:0X5740", &vid, &pid));
	assert(vid == 0x0483 && pid == 0x5740);
	assert(system_profile_parse_usb_section("1:2", &vid, &pid));
	assert(vid == 0x0001 && pid == 0x0002);

	const char *invalid[] = {
		"",
		"MiSTer",
		"SNES",
		"video=640x480",
		"0000:14f7",
		"16d0:0000",
		"16d0:",
		":14f7",
		"16d0:14f7:01",
		"16d00:14f7",
		"16d0:14f70",
		" 16d0:14f7",
		"16d0:14f7 ",
		"+16d0:14f7",
		"-1:14f7",
		"16g0:14f7",
		"0x:14f7",
	};
	for (size_t i = 0; i < sizeof(invalid) / sizeof(invalid[0]); ++i)
	{
		assert(!system_profile_parse_usb_section(invalid[i], &vid, &pid));
	}
	assert(!system_profile_parse_usb_section(0, &vid, &pid));

	vid = 0;
	pid = 0;
	assert(system_profile_section_matches("16d0:14f7", &vid, &pid));
	assert(vid == 0x16d0 && pid == 0x14f7);
	assert(system_profile_section_matches("0x1209:0xabcd", &vid, &pid));
	assert(vid == 0x1209 && pid == 0xabcd);
	assert(!system_profile_section_matches("cafe:babe", &vid, &pid));
	assert(!system_profile_section_matches("16d0:1460", &vid, &pid));
	assert(!system_profile_section_matches("MiSTer", &vid, &pid));
	assert(!system_profile_section_matches("SNES", &vid, &pid));

	remove_device(device1);
	remove_device(device2);
	rmdir(root);

	puts("system profile identity test passed");
	return 0;
}

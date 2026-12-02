// SPDX-License-Identifier: Apache-2.0
#ifndef INITCHECK_PROFILE_H
#define INITCHECK_PROFILE_H
#include "../preinit/PreInitProfile.h"
#define INITCHECK_PROPERTY_PREFIX "sys." PREINIT_HARDWARE "."
#define INITCHECK_USER_DEVICE "/dev/block/" PREINIT_USER_PART
#define INITCHECK_USER_SIZE "/sys/class/block/" PREINIT_USER_PART "/size"
#endif

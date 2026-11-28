#pragma once
// Source compatibility with the pre-1.1 product name. OGEN (Open Geometry Engine) was called
// PHISIKS before 1.1.0. Code written against PHISIKS keeps compiling: the installed SDK provides
// deprecated forwarding headers "Phisiks/<module>/<header>.h" that include this file, so the old
// namespace and version macros resolve to the OGEN ones.
//
// Deprecated: include "Ogen/..." and use Ogen:: and OGEN_*. These aliases may be removed in a
// future major version.
#include "Ogen/Version.h"

namespace Ogen {}
namespace Phisiks = Ogen;

#ifndef PHISIKS_VERSION_MAJOR
#define PHISIKS_VERSION_MAJOR OGEN_VERSION_MAJOR
#define PHISIKS_VERSION_MINOR OGEN_VERSION_MINOR
#define PHISIKS_VERSION_PATCH OGEN_VERSION_PATCH
#define PHISIKS_VERSION_STRING OGEN_VERSION_STRING
#define PHISIKS_VERSION OGEN_VERSION
#endif

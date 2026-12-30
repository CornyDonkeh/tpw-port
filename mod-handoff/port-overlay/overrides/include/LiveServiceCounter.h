// Temporary display-only service occupancy hook. GPL-3.0-or-later.
#pragma once
class CObject;
namespace service_counter { bool Enabled(); const char16_t* Text(CObject* object); }

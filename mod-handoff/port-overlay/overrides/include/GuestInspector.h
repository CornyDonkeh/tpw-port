// Optional pinned visitor inspector. GPL-3.0-or-later.
#pragma once
class CThing;
namespace guest_inspector {bool Enabled();bool Pin(CThing*,bool followCamera=true);void Draw();void FollowCamera();}

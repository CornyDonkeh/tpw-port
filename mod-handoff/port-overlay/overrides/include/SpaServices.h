// Optional luxury spa hooks. GPL-3.0-or-later.
#pragma once
#include <cstdint>
class CPerson; class CObject;
namespace spa { bool Enabled(); bool IsSpa(uint16_t id); void CompleteVisit(CPerson*, CObject*); void UpdateDecorations(); }

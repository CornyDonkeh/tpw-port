# GPL-3.0-or-later. Test the exact production body without linking unrelated engine routines.
from pathlib import Path
import sys
source=Path(sys.argv[1]).read_text()
start=source.index("void CStaffDB::CountStaffTypes() {")
brace=source.index("{", start)
depth=1
end=brace+1
while depth:
    depth += (source[end]=="{")-(source[end]=="}")
    end += 1
preamble = """#include <cstdint>
#include <cstring>
#include "Debug.h"
#include "MainBalance.h"
#include "StaffDB.h"
#include "ThingReceivers.h"
#include "World.h"
#include "UnlimitedStaff.h"
namespace { constexpr uint16_t kNoStaffThing=0; constexpr const char* kBadThing="Thing zero must be empty"; }
"""
Path(sys.argv[2]).write_text(preamble+source[start:end]+"\n")

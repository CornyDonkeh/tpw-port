// Optional parallel service gameplay hook. GPL-3.0-or-later.
#pragma once
class CObject;
class CWorld;
class CPerson;
namespace parallel_service { bool Enabled(); int TickVisit(int remaining); bool ShouldLeave(int remaining,int happiness,bool closed); bool CanCancelLeaving(int remaining,int happiness,bool closed); void RenewVisitIfHappy(CPerson* person); void RefreshVisitorWindows(CWorld* world); int ExternalAttractionPoints(int base,int bonus,int age,bool coaster); int AppealScore(int score,int age,int days,int multiplier,bool coaster,int ui); bool Prepare(CObject* object); bool RapidEntry(CObject* object); void UnlockStarterServices(CWorld* world); int RestaurantToiletRelief(CObject* object); }

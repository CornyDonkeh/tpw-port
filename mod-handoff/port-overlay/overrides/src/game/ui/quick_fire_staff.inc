// GPL-3.0-or-later. Included by the native All Staff panel.
namespace quick_fire {
constexpr int kBootId = 0x6f10;
// The draw-object hash used by the individual staff window's fire button (0x50c).
constexpr uint32_t kFireArtwork = 0x16d7940bu;
void AttachBoot(InterfaceWindow* row) {
    const auto r = row->mRect;
    const int size = r.mBottom - r.mTop - 2;
    auto* boot = row->CreateObject(1, 1, kBootId, r.mRight - size - 2, r.mTop + 1, r.mRight - 2, r.mBottom - 1);
    boot->SetDrawObject(DrawObjectLibrary::FindDrawObject(kFireArtwork));
    boot->setZ(static_cast<int16_t>(row->mZ + 1));
    CoolRect text = row->mClientRect;
    text.mRight = static_cast<int16_t>(r.mRight - size - 4);
    row->SetClientRect(&text);
}
// Rows are recycled as the list scrolls/sorts. Resolve the current data at click time.
bool HandleClick(InterfaceListControl2* list, int message, int a, int b) {
    if (message != 0x11006 || !list->mItemWindows) return false;
    const int x = static_cast<int16_t>(b >> 16), y = static_cast<int16_t>(b);
    for (int i = 0; i < list->mVisibleRows; ++i) {
        const int index = list->mTopEntry + i;
        if (index < 0 || index >= list->mItemCount) continue;
        auto* row = list->mItemWindows[i];
        auto* boot = row ? row->GetWindow(kBootId) : nullptr;
        if (!boot || !boot->mRect.PointIn(x, y)) continue;
        // Double-click events are consumed too: each click fires just one worker.
        int32_t data = 0;
        list->GetData(index, &data);
        if (data == 0) return true;
        auto* staff = reinterpret_cast<CStaff*>(DataThing(data));
        list->RemoveItem(index); // drop the reference before native KillMe destroys it
        staff->SackMe();         // native final wage and smoke effect, without dialog
        list->UpdateDisplay();
        return true;
    }
    return false;
}
} // namespace quick_fire

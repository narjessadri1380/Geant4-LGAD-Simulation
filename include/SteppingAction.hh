//این فایل شناسنامه میکروسکوپ ماست تا به سیستم بگوید در هر گام به چه ابزارهایی نیاز داریم.
//محافظ‌های فراخوانی (Include Guards) برای جلوگیری از چندبار خوانده شدن فایل.
#ifndef SteppingAction_h
#define SteppingAction_h 1
//فراخوانی کلاس پایه و استاندارد Geant4 برای مدیریت گام‌ها (G4UserSteppingAction) و همچنین متغیرهای سراسری.
#include "G4UserSteppingAction.hh"
#include "globals.hh"
//اعلان پیش‌رونده (Forward Declaration) کلاس EventAction. چون کلاس گام باید اطلاعات انرژی را به رویداد (Event) تحویل دهد، باید بداند چنین کلاسی وجود دارد.
namespace B1
{

class EventAction;
//تعریف کلاس اختصاصی ما که از کلاس استاندارد ارث‌بری می‌کند. در سازنده کلاس، دقیقاً مانند منطقی که قبلاً دیدیم، یک اشاره‌گر از EventAction گرفته می‌شود (تزریق وابستگی).
class SteppingAction : public G4UserSteppingAction
{
  public:
    SteppingAction(EventAction* eventAction);
    virtual ~SteppingAction() = default;
//این مهم‌ترین تابعِ این فایل است. Geant4 در هر قدمی که هر ذره در محیط برمی‌دارد، این تابع را به صورت خودکار اجرا کرده و اطلاعاتِ آن گام (step) را به عنوان ورودی به آن می‌دهد.
    virtual void UserSteppingAction(const G4Step* step);

//در بخش خصوصی، یک اشاره‌گر برای ذخیره آدرس کلاس Event تعریف شده است. همچنین یک تابعِ کمکیِ اختصاصی به نام GetRegionID نوشته‌اید که قرار است بررسی کند ذره الان دقیقاً در کدام لایه از آشکارساز قرار دارد.
  private:
    EventAction* fEventAction = nullptr;
    G4int GetRegionID(const G4Step* step);
};

}

#endif

//محافظ‌های فراخوانی (Include Guards) برای جلوگیری از تداخل و چندبار خوانده شدن فایل.
#ifndef B1DetectorConstruction_h
#define B1DetectorConstruction_h 1
//فراخوانی کلاس پایه و استاندارد Geant4 برای ساخت هندسه (Geometry) و همچنین متغیرهای سراسری.
#include "G4VUserDetectorConstruction.hh"
#include "globals.hh"
//استفاده از "اعلان پیش‌رونده" (Forward Declaration) برای معرفی دو کلاس بسیار مهمِ هندسی، بدون اینکه فایل‌های سنگین آن‌ها را در اینجا اینکلود کنیم.
class G4LogicalVolume;
class G4VPhysicalVolume;
//تعریف کلاس اختصاصی ما که از کلاس استاندارد ساخت‌وساز Geant4 ارث‌بری می‌کند. سازنده و مخرب آن نیز روی حالت پیش‌فرض تنظیم شده‌اند.
namespace B1
{

class DetectorConstruction : public G4VUserDetectorConstruction
{
public:
    DetectorConstruction() = default;
    virtual ~DetectorConstruction() = default;
//این مهم‌ترین تابع در این فایل است. تابع Construct وظیفه ساخت و ساز را بر عهده دارد و در نهایت خروجیِ آن، یک اشاره‌گر به فیزیکِ محیط کُل (Physical Volume) است.
    virtual G4VPhysicalVolume* Construct() override;

//در اینجا توابعی به نام Getter تعریف شده است. این توابع به سایر کلاس‌ها (مثلاً کلاس SteppingAction) اجازه می‌دهند بپرسند: "آیا ذره الان داخل لایه کاتد است یا بادی؟".
    // Getters
    G4LogicalVolume* GetCathodeVolume() const   { return fCathodeLogical; }
    G4LogicalVolume* GetNppVolume() const       { return fNppLogical; }
    G4LogicalVolume* GetGainVolume() const      { return fGainLogical; }
    G4LogicalVolume* GetBulkVolume() const      { return fBulkLogical; }
    G4LogicalVolume* GetSubstrateVolume() const { return fSubstrateLogical; }
    G4LogicalVolume* GetAnodeVolume() const     { return fAnodeLogical; }
    G4LogicalVolume* GetCopperVolume() const    { return fCopperLogical; }
    G4LogicalVolume* GetFR4Volume() const       { return fFR4Logical; }


//در بخش خصوصی، اشاره‌گرهایی برای حجم‌های منطقی (Logical Volumes) هر لایه تعریف شده و مقدار اولیه آن‌ها روی nullptr (خالی) تنظیم شده است تا بعداً در فایل اجرایی پر شوند.
private:

    G4LogicalVolume* fCathodeLogical   = nullptr;
    G4LogicalVolume* fNppLogical       = nullptr;
    G4LogicalVolume* fGainLogical      = nullptr;
    G4LogicalVolume* fBulkLogical      = nullptr;
    G4LogicalVolume* fSubstrateLogical = nullptr;
    G4LogicalVolume* fAnodeLogical     = nullptr;
    G4LogicalVolume* fCopperLogical    = nullptr;
    G4LogicalVolume* fFR4Logical       = nullptr;
};

}

#endif

//اینجا دقیقاً همان‌جایی است که آجر روی آجر گذاشته می‌شود. در Geant4 ساخت هر قطعه سه مرحله دارد:
//۱. Solid (حجم هندسی): شکل و ابعاد (مثلاً مکعب، استوانه).
//۲. Logical (حجم منطقی): ترکیبِ شکل هندسی + جنس ماده (مثلاً مکعبِ آلومینیومی).
//۳. Physical (حجم فیزیکی): قرار دادن حجم منطقی در یک مختصات خاص در فضا.

//فراخوانی ابزارهای ساخت‌وساز Geant4. ابزار G4NistManager دیتابیس آماده‌ای از تمام مواد و عناصر جدول تناوبی است. ابزار G4SystemOfUnits برای استفاده از واحدهایی مثل mm و um است.
#include "DetectorConstruction.hh"

#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4NistManager.hh"
#include "G4PVPlacement.hh"
#include "G4SystemOfUnits.hh"
#include "G4VisAttributes.hh"
#include "G4Element.hh"
#include "G4Material.hh"

namespace B1
{
//شروع تابع ساخت. ابتدا مدیر مواد (NIST) را صدا می‌زنیم. متغیر checkOverlaps به Geant4 می‌گوید بررسی کند که آیا لایه‌ها اشتباهاً در هم فرو رفته‌اند یا خیر.
G4VPhysicalVolume* DetectorConstruction::Construct()
{
    auto nist = G4NistManager::Instance();
    G4bool checkOverlaps = true;

    //-------------------------
    // Materials (SAFE VERSION)
    //-------------------------
//استخراج مواد آماده (خلاء، سیلیکون، آلومینیوم و مس) از دیتابیس استاندارد Geant4.
    auto Vacuum = nist->FindOrBuildMaterial("G4_Galactic");
    auto Si     = nist->FindOrBuildMaterial("G4_Si");
    auto Al     = nist->FindOrBuildMaterial("G4_Al");
    auto Cu     = nist->FindOrBuildMaterial("G4_Cu");

//چون ماده FR4 (فیبر مدار چاپی) در دیتابیس آماده نیست، در اینجا به صورت دستی و با ترکیب ۴ عنصر (کربن، هیدروژن، اکسیژن، سیلیکون) با چگالی 1.86 g/cm3 ساخته شده است.
    // =========================
    // 🔥 FR4 (manual stable)
    // =========================
    G4Element* C  = nist->FindOrBuildElement("C");
    G4Element* H  = nist->FindOrBuildElement("H");
    G4Element* O  = nist->FindOrBuildElement("O");
    G4Element* Si_el = nist->FindOrBuildElement("Si");

    G4double density = 1.86 * g/cm3;

    auto FR4 = new G4Material("FR4", density, 4);
    FR4->AddElement(C, 0.24);
    FR4->AddElement(H, 0.02);
    FR4->AddElement(O, 0.28);
    FR4->AddElement(Si_el, 0.46);

    //-------------------------
    // World
    //-------------------------
//ساخت World (دنیای مادر). در Geant4 همه چیز باید درون یک جعبه بزرگتر به اسم World قرار بگیرد. ابعاد این جعبه اینجا $5 \times 5 \times 5$ میلی‌متر است، جنس آن خلاء (Vacuum) است و دقیقاً در مرکز مختصات (G4ThreeVector()) قرار گرفته است.
    auto solidWorld = new G4Box("World", 5*mm, 5*mm, 5*mm);

    auto logicWorld =
        new G4LogicalVolume(solidWorld, Vacuum, "World");

    auto physWorld =
        new G4PVPlacement(
            nullptr,
            G4ThreeVector(),
            logicWorld,
            "World",
            nullptr,
            false,
            0,
            checkOverlaps);

    //-------------------------
    // Dimensions
    //-------------------------
//تعریف ابعاد آشکارساز. مساحت مقطع $5 \times 5$ میلی‌متر است و ضخامت هر لایه (T) بر حسب میکرومتر (um) مشخص شده است.
    G4double sizeXY = 5.*mm;

    G4double cathodeT   = 0.30*um;
    G4double nppT       = 1.00*um;
    G4double gainT      = 1.00*um;
    G4double bulkT      = 45.0*um;
    G4double substrateT = 300.*um;
    G4double anodeT     = 0.50*um;
    G4double copperT    = 35.*um;
    G4double fr4T       = 1000.*um;

    //-------------------------
    // Solids
    //-------------------------
//ساخت هندسه (Solid) لایه‌ها. نکته بسیار مهم: در Geant4، دستور G4Box نصف ابعاد را می‌گیرد (Half-length). برای همین همه ابعاد تقسیم بر ۲ شده‌اند.
    auto sCathode   = new G4Box("Cathode", sizeXY/2, sizeXY/2, cathodeT/2);
    auto sNpp       = new G4Box("Npp", sizeXY/2, sizeXY/2, nppT/2);
    auto sGain      = new G4Box("Gain", sizeXY/2, sizeXY/2, gainT/2);
    auto sBulk      = new G4Box("Bulk", sizeXY/2, sizeXY/2, bulkT/2);
    auto sSubstrate = new G4Box("Substrate", sizeXY/2, sizeXY/2, substrateT/2);
    auto sAnode     = new G4Box("Anode", sizeXY/2, sizeXY/2, anodeT/2);
    auto sCopper    = new G4Box("Copper", sizeXY/2, sizeXY/2, copperT/2);
    auto sFR4       = new G4Box("FR4", sizeXY/2, sizeXY/2, fr4T/2);

    //-------------------------
    // Logical volumes
    //-------------------------
//چسباندن مواد به هندسه‌ها برای ساخت حجم منطقی (Logical Volume). مثلاً کاتد از جنس آلومینیوم (Al) و بادی از جنس سیلیکون (Si) تنظیم شده است.
    fCathodeLogical   = new G4LogicalVolume(sCathode, Al, "Cathode");
    fNppLogical       = new G4LogicalVolume(sNpp, Si, "Npp");
    fGainLogical      = new G4LogicalVolume(sGain, Si, "Gain");
    fBulkLogical      = new G4LogicalVolume(sBulk, Si, "Bulk");
    fSubstrateLogical = new G4LogicalVolume(sSubstrate, Si, "Substrate");
    fAnodeLogical     = new G4LogicalVolume(sAnode, Al, "Anode");
    fCopperLogical    = new G4LogicalVolume(sCopper, Cu, "Copper");
    fFR4Logical       = new G4LogicalVolume(sFR4, FR4, "FR4");

    //-------------------------
    // Placement
    //-------------------------
//این یک ترفند فوق‌العاده هوشمندانه در زبان ++C است (به نام Lambda Function). به جای اینکه برای تک‌تک لایه‌ها مختصات Z را دستی حساب کنید، این تابع یک Z اولیه (-700 um) در نظر می‌گیرد و با فرستادن هر لایه، مرکز آن لایه را محاسبه کرده (z += thickness/2)، آن را در دنیای مادر (logicWorld) قرار می‌دهد و سپس به اندازه نصف دیگرِ لایه جلو می‌رود تا آماده قرار دادن لایه بعدی شود.
    G4double z = -700.*um;

    auto PlaceLayer =
    [&](G4LogicalVolume* lv,
        G4double thickness,
        const G4String& name)
    {
        z += thickness/2.;

        new G4PVPlacement(
            nullptr,
            G4ThreeVector(0,0,z),
            lv,
            name,
            logicWorld,
            false,
            0,
            checkOverlaps);

        z += thickness/2.;
    };
//چیدن لایه‌های آشکارساز روی هم دقیقاً به ترتیبی که نوشته شده‌اند (از کاتد تا FR4).
    PlaceLayer(fCathodeLogical,   cathodeT,   "Cathode");
    PlaceLayer(fNppLogical,       nppT,       "Npp");
    PlaceLayer(fGainLogical,      gainT,      "Gain");
    PlaceLayer(fBulkLogical,      bulkT,      "Bulk");
    PlaceLayer(fSubstrateLogical, substrateT, "Substrate");
    PlaceLayer(fAnodeLogical,     anodeT,     "Anode");
    PlaceLayer(fCopperLogical,    copperT,    "Copper");
    PlaceLayer(fFR4Logical,       fr4T,       "FR4");

    //-------------------------
    // Visualization
    //-------------------------
//بخش مصورسازی (Visualization). در اینجا دنیای مادر نامرئی می‌شود تا داخل آن را ببینیم. سپس برای لایه‌های مختلف رنگ‌هایی (قرمز، آبی، سبز) به صورت توپر (Solid) تعریف می‌شود تا در نرم‌افزار گرافیکی قابل تفکیک باشند.
    logicWorld->SetVisAttributes(G4VisAttributes::GetInvisible());

    auto red    = new G4VisAttributes(G4Colour(1,0,0));
    auto blue   = new G4VisAttributes(G4Colour(0,0,1));
    auto green  = new G4VisAttributes(G4Colour(0,1,0));
    auto yellow = new G4VisAttributes(G4Colour(1,1,0));

    red->SetForceSolid(true);
    blue->SetForceSolid(true);
    green->SetForceSolid(true);
    yellow->SetForceSolid(true);

    fGainLogical->SetVisAttributes(red);
    fBulkLogical->SetVisAttributes(blue);
    fSubstrateLogical->SetVisAttributes(green);
    fCopperLogical->SetVisAttributes(yellow);
//در نهایت، کلِ دنیای ساخته شده (که آشکارساز درون آن است) به هسته Geant4 تحویل داده می‌شود.
    return physWorld;
}

}

//خلاصه نکات و نحوه نوشتن کلاس DetectorConstruction
//چهار تا قانون داریم برای نوشتن این فایل:
//۱. قانون سه‌گانه ساخت (Solid -> Logical -> Physical):
//هرگز نمی‌توانید مستقیماً یک شکل را در فضا قرار دهید. ابتدا باید شکل آن را بکشید (G4Box یا G4Tubs)، سپس به آن روح و جنس بدهید (G4LogicalVolume) و در نهایت به آن مختصات بدهید و آن را درون یک حجم مادر قرار دهید (G4PVPlacement).

//۲. قانون نصف طول (Half-Length Rule):
//تمام کلاس‌های هندسیِ اولیه در Geant4، ابعاد را به صورت "نصف" دریافت می‌کنند. مثلاً اگر یک مکعب با طول ضلع 10 mm می‌خواهید، باید در G4Box عدد 5 mm را وارد کنید (چون از مرکز به اندازه ۵ میلی‌متر به راست و ۵ میلی‌متر به چپ می‌رود).

//۳. اهمیت حجم مادر (Mother Volume):
//هر حجم فیزیکی (G4PVPlacement) باید درون یک حجم منطقیِ دیگر (Mother Logical) قرار بگیرد. تنها استثنای این قاعده، خودِ World است که مادر ندارد (nullptr). نکته حیاتی: اگر حجم فرزندی از ابعاد حجم مادرش بیرون بزند، شبیه‌سازی شما خطای Overlap می‌دهد و متوقف می‌شود.

//۴. استفاده از Getterها برای تحلیل داده:
//همان‌طور که در فایل .hh دیدید، برای حجم‌های منطقی توابع Getter نوشتید. دلیلش این است که بعداً وقتی ذره در حال حرکت است، کلاس SteppingAction می‌تواند از طریق این توابع بررسی کند: "آیا ذره در فلان استپ، وارد حجم Gain شده است؟ اگر بله، انرژی را در نمودارِ Gain ثبت کن."

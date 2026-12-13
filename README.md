# ХАР СҮҮДЭР (KHAR SUUDER)

**Монголын сэтгэлзүйн аймшгийн survival тоглоом.**

> Чи харанхуйгаас зугтаж чадна. Харин өөрийнхөө сүүдрээс зугтаж чадахгүй.

Өвлийн 1998 он. Хойд Монголын алслагдсан сууринд ганцаараа ирсэн мэт санагдах ч зам дээрх мөр хоёр хүнийх. Нэг нь чинийх биш.

## Төслийн төлөв

**Vertical slice prototype — Unreal Engine 5.6 C++ эх код.** Эхний бүлгийн хөдөлгөөн, гар чийдэн, баримт цуглуулах, тэмдэглэлийн дэвтэр, харилцан ярианы сонголт, stalker AI, процедурын салхины fallback аудио болон greybox level generator байна.

Энэ repository-д одоогоор Windows executable эсвэл баталгаажсан `.umap` файл байхгүй. GitHub-ийн Python/static validation нь Unreal C++ компайлтай адил биш. Бодит build хийхийн тулд Windows дээр Unreal Engine 5.6 болон C++ toolchain суусан runner шаардлагатай.

## Demo-ийн агуулга

- Нэгдүгээр биеийн хөдөлгөөн, mouse look.
- 420 секундийн батарейтай гар чийдэн.
- E товчоор харилцах, гэр бүлийн зураг зэрэг баримт цуглуулах.
- J товчоор Монгол хэл дээрх тэмдэглэлийн дэвтэр нээх.
- Үл таних эмэгтэйн хоёр сонголттой яриа; сонголт бүр дараагийн зорилгыг өөрчилнө.
- Харах болон дуу чимээнд хариу үйлдэл үзүүлэх stalker AI prototype.
- Тодорхой бус интервалтай процедурын нам давтамжийн салхи; editor-д аудио asset оноох боломж.
- F5 хадгалах, F9 ачаалах.

## Windows / Unreal Engine 5.6

### Шаардлага

- Windows 10/11 x64
- Unreal Engine 5.6 суулгасан байх
- Visual Studio 2022 C++ workload, Windows SDK
- Unreal Engine-ийн PythonScriptPlugin
- PowerShell

### Локал build

1. Repository-г clone хийнэ.
2. `UE_ROOT` environment variable-г Unreal Engine 5.6 суусан хавтас руу заана. Жишээ: `C:/Program Files/Epic Games/UE_5.6`.
3. `Suuder.uproject` дээр Generate Visual Studio project files ажиллуулна.
4. `scripts/build_windows_demo.ps1 -GenerateMap` ажиллуулна.
5. Дараа нь `scripts/build_windows_demo.ps1 -Package` ажиллуулна.
6. Амжилттай package гарвал `Build/WindowsDemo` дотор байна.

### GitHub Actions runner

`.github/workflows/windows-demo.yml` нь manual workflow. Үүнийг ажиллуулахын тулд repository-д `self-hosted`, `Windows`, `X64`, `UnrealEngine-5.6` label-тай, Unreal Engine 5.6 суусан Windows runner холбож, runner process-д `UE_ROOT` тохируулсан байх шаардлагатай. GitHub-hosted Ubuntu runner Unreal Engine-ийг өөрөө татаж суулгахгүй.

## Controls

| Товч | Үйлдэл |
|---|---|
| WASD | Хөдлөх |
| Mouse | Харах |
| F | Гар чийдэн |
| Left Shift | Гүйх (stalker сонсож чадна) |
| E | Харилцах / авах |
| J | Тэмдэглэл |
| 1 / 2 | Ярианы сонголт |
| F5 | Хадгалах |
| F9 | Ачаалах |

## Level үүсгэх

`Content/Python/create_vertical_slice_map.py` нь Unreal Editor 5.6 дотор `/Game/Maps/L_SnowRoad` greybox level үүсгэнэ. Script ажиллуулахын өмнө C++ module компайл болсон байх ёстой. Greybox нь primitive mesh ашигласан layout prototype бөгөөд final art биш.

## Одоогийн хязгаарлалт

- Unreal Engine 5.6 дээр бодит compile/UHT, Editor runtime, NavMesh pathfinding, packaged executable-г одоогоор баталгаажуулаагүй.
- Stalker нь primitive mesh ашигласан prototype; animation, stealth search/retreat, final behavior дутуу.
- Процедурын салхи нь түр орлуулагч; мэргэжлийн soundscape, voice acting хийгдээгүй.
- Level нь greybox; final Mongolian environment art, character models, VFX болон soundtrack байхгүй.
- Бүлгийн бүх 6–8 цагийн өгүүлэмж биш, зөвхөн эхний бүлгийн тоглох боломжтой хэсгийг хөгжүүлж байна.

## Development

Нэг vertical slice-г бодит Unreal Editor дээр compile, playtest, package хийж баталгаажуулсны дараа дараагийн бүлэгт шилжинэ. Зохиомол домог, уламжлалт зан үйлийн талаар бодит түүх мэт төөрөгдүүлэхгүй.

## License

Одоогоор license сонгоогүй. Тусгайлан нэмэх хүртэл бүх эрх хуулиар хамгаалагдана.

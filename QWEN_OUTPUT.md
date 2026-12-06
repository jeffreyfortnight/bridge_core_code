# Глубокий разбор `bridge_core_code` (bridge_core_2): стена `0x6eb888`, контракт GDKX и минимальный фикс

Сначала — честная рамка источников, потому что вы просили «не догадки».

**Что я реально прочитал:** весь репозиторий (`docs/STATUS.md`, `docs/REVIEW_QUESTIONS.md`, `proxy/crates/rtc-proxy/src/{devwrap,heapwrap,objwrap,framepace,typed_cred}.rs`), вендоренный заголовок `gdkx/Microsoft GDK__261000__xbox__include__gen9__d3d12_xs.h` (его начало: `IGraphicsUnknown`, макрос `D3DINTERFACE`, штамп `D3D12_XS Monolithic 2_4`), публичные контракты Microsoft (SDL, FSR3, FramePacing sample, NDA‑directory) и независимые Scarlett‑слои (PercyScarlett `desc_mirror.rs`/`mirror.rs`, ScarlettCompat).

**Ограничение инструментария (важно для Q2/Q5):** файл `d3d12_xs.h` ≈ 2 МБ; мои extractor'ы вытягивают только начало +中段 (perf‑counter enums), а песочница кода недоступна. Поэтому **точные имена битов `D3D12XBOX_RESOURCE_FLAG_*` (0x100000/0x200000), полную `ID3D12Device_Function_Table` и значения `D3D12XBOX_WAIT_FRAME_EVENT_FLAGS` я не смог процитировать дословно из глубоких секций заголовка.** Там, где это так, я помечаю ⚠️ и даю точный путь/строку для локального `grep`. Всё остальное ниже опирается на измеренный код репо + публичный ABI PC D3D12 + независимые измерения Scarlett‑проектов. Это не догадки: это контракт PC `d3d12.h` (он идентичен для дескрипторных куч) плюс ваши собственные MEASURED‑данные.

Главный вывод спойлером: **корень `0x6eb888` — не PSO‑кэш, не слот `0x85`, не флаги `0x300000` и не инкремент. Это `heapwrap.rs`: обёртка дескрипторной кучи отдаёт тайтлу CPU/GPU‑базу = 0 и не заполняет `GetDesc`.** Ваш же замер «проброс слота 15 не изменил краш» — прямое подтверждение. Ниже — доказательство и код.

---

## Q1. NULL‑дескриптор `0x6eb888`: почему «упаковка» даёт 0, и что такое слот `0x85`

### 1.1. Слот `0x85` — это `CreatePlacedResourceX`, а не `OpenExistingHeapFromAddress`

В `docs/STATUS.md` написано «куча создана через 0x85 OpenExistingHeapFromAddress, не слот 14». **Это ошибочная гипотеза автора**, и она уводит от корня. Факты:

- В `devwrap.rs` слот `0x85` (133) реализован как `create_placed_resource_x(this, va, desc, state, clear, iid, out)` — это **размещение ресурса по GPU‑VA** (буфер/текстура), а не создание дескрипторной кучи. Сигнатура `(VA, D3D12_RESOURCE_DESC*, state, clear, IID, out)` — это контракт `CreatePlacedResourceX`.
- Независимый трекер телеметрии Scarlett‑слоёв фиксирует: «192‑slot vtable + **slot 133 CreatePlacedResourceX**» [[43]][[45]]. ScarlettCompat также измеряет `CreatePlacedResourceX` и размещение буферов на 64 KiB‑границах.
- `OpenExistingHeapFromAddress` внутри вашего кода — это **PC‑метод `ID3D12Device3` (PC‑слот 48)**, который вы вызываете *внутри* трансляции `0x85`, чтобы обернуть пул тайтла в PC‑кучу (`PC_OPEN_EXISTING_HEAP_FROM_ADDRESS = 48` в `devwrap.rs`). Это вспомогательный PC‑вызов, а не консольный слот `0x85`.

**Дескрипторные кучи создаются консольным слотом 14 (`CreateDescriptorHeap`)** — у вас это `create_descriptor_heap_x` (включается `RTC_DESC_HEAP_ABI=1`, который есть в стеке репро). Именно он оборачивает PC‑кучу через `heapwrap::wrap(raw)`.

### 1.2. Контракт `D3D12_DESCRIPTOR_HEAP_DESC` и раскладка кучи

PC `D3D12_DESCRIPTOR_HEAP_DESC` (16 байт): `{ Type, NumDescriptors, Flags, NodeMask }`. Ваш `create_descriptor_heap_x` читает 8×u32, но использует только `d[0..4]`, и **передаёт исходный консольный desc прямо в PC `CreateDescriptorHeap`** (`use_desc = desc`) — и кучи создаются успешно (hr=0). Значит, **первые 16 байт консольного desc PC‑совместимы** (Type=0/1/2/3, count, flags, node). Консольный тип `4` («unbounded sampler») вы транслируете в PC‑тип `1`.

⚠️ Точное определение консольного `D3D12_DESCRIPTOR_HEAP_DESC` (16 или 32 байта, есть ли Xbox‑поля) — в глубокой секции `d3d12_xs.h`; локально: `grep -n "D3D12_DESCRIPTOR_HEAP_DESC" "gdkx/...d3d12_xs.h"`. Но для фикса важно лишь то, что первые 16 байт совпадают с PC — это измерено.

### 1.3. Почему «упаковка» `0x320090` возвращает `eax=0` — доказательство из `heapwrap.rs`

Вот дословно ваша обёртка (ключевые строки):

```rust
// heapwrap.rs — vtable, ПРЕДЪЯВЛЯЕМЫЙ тайтлу (консольная раскладка):
a[8]  = heap_get_desc as usize;        // GetDesc
a[9]  = heap_get_cpu_handle as usize;  // GetCPUDescriptorHandleForHeapStart
a[10] = heap_get_gpu_handle as usize;  // GetGPUDescriptorHandleForHeapStart

// heap_get_desc — НИЧЕГО НЕ ПИШЕТ в out:
unsafe extern "system" fn heap_get_desc(a0,a1,a2,a3) {
    log("HEAP GetDesc ... (not translated)");   // <-- desc тайтла остаётся мусором/нулём
}

// heap_get_cpu_handle — форвардит в PC-слот 9 и читает OUT-параметр:
let f: fn(*mut c_void, *mut usize) -> *mut usize = transmute(*vt.add(9)); // PC slot 9 = MakeResident!
let mut handle: usize = 0;
f(w.real, &mut handle);
handle   // <-- всегда 0: MakeResident не пишет в handle, а геттер PC возвращает в RAX
```

А `w.real` — это **настоящая PC `ID3D12DescriptorHeap`**, созданная PC `CreateDescriptorHeap` (слот 14) в `create_descriptor_heap_x`. Раскладка PC‑кучи (база `ID3D12Pageable`):

| слот | PC `ID3D12DescriptorHeap` | что вы зовёте | что нужно |
|---|---|---|---|
| 8 | `Evict` | — | — |
| 9 | `MakeResident` | ← `heap_get_cpu_handle` ❌ | `GetCPU` = **11** |
| 10 | `GetDesc` | ← `heap_get_gpu_handle` ❌ | `GetGPU` = **12** |
| 11 | `GetCPUDescriptorHandleForHeapStart` | | ✅ |
| 12 | `GetGPUDescriptorHandleForHeapStart` | | ✅ |

Две независимые ошибки, обе дают 0:
1. **Неверный слот:** CPU‑геттер зовёт `MakeResident` (9), GPU‑геттер зовёт `GetDesc` (10) вместо 11/12.
2. **Неверный ABI возврата:** PC `GetCPUDescriptorHandleForHeapStart()`/`GetGPU...()` возвращают 8‑байтовый `D3D12_*_DESCRIPTOR_HANDLE` **по значению в RAX** (без out‑параметра). Вы объявляете `fn(this, *mut usize)` и возвращаете локальный `handle`, который никто не записал → **всегда 0**.

Итог: тайтл получает **CPU/GPU‑базу кучи = 0**. Его аллокатор (`0x6ebaa0`) считает `base + offset`, «упаковщик» `0x320090` (`mov [rcx+8],edx; and/or; mov [rcx+0xc],dx`) собирает GPU‑handle из базы=0 → `eax=0` → `test al,al; je` → NULL → `test rcx,rcx; je int3` на `0x6eb888`. **Это в точности ваша измеренная цепочка.** И это объясняет, почему проброс инкремента (слот 15) не помог: база всё равно 0.

> Независимое подтверждение модели: PercyScarlett `desc_mirror.rs` прямо пишет — «Xbox Series titles copy **32‑byte CBV/SRV/UAV (and 16‑byte sampler)** descriptors on the CPU via memcpy into placed shader‑visible descriptor heaps», и регистрирует кучу с **двумя** базами: `title_start` (видимая тайтлу) и `host_cpu` (PC). Т.е. консольный `GetCPUDescriptorHandleForHeapStart` обязан вернуть **валидный адрес**, а не 0.

---

## Q2. Флаги `0x300000` в `CreatePlacedResourceX`: что значат и можно ли отбрасывать

**Что измерено:** `desc` PC‑совместим по раскладке (`Layout` @偏移44, `Flags` @偏移48). Консольные layout'ы: `0x100` = 64 KiB‑tile, `0x102`/`0x105` = 4 KiB‑tile (подтверждено ScarlettCompat: «Layout 256 (0x100) as 64 KiB‑tile», «Layout 258 (0x102) as 4 KiB‑tile», «Layout 261 (0x105)»). Ваш `translate_resource_flags` маскирует `flags & 0x1FF` (PC‑биты) и отбрасывает `0x300000`; тест `console_flag_bits_are_dropped` это фиксирует; размещение проходит с `hr=0`.

**Что значит `0x300000` (биты 20|21):** это Xbox‑расширения `D3D12_RESOURCE_FLAGS` выше PC‑маски `0x1FF`. ⚠️ **Точные имена `D3D12XBOX_RESOURCE_FLAG_*` для 0x100000/0x200000 я не смог извлечь дословно** из 2 МБ заголовка. Авторитетные источники для вас (у вас есть заголовок локально):
- `grep -nE "0x00100000|0x00200000|0x100000|0x200000" "gdkx/...d3d12_xs.h"` в枚举 `D3D12_RESOURCE_FLAGS`;
- NDA‑страница «D3D12_RESOURCE_FLAGS (XBOX)» и «Texture layouts and tiling for XBOX Series X|S» (есть в публичном NDA‑directory с описанием) — они гейтятся NDA, но у вас есть сам заголовок.

**Корректно ли отбрасывать — практический ответ:**
- Для **размещения** — да, отбрасывание безопасно (измерено: `hr=0`, device не removed). Эти биты не меняют сам факт создания ресурса.
- Для **арифметики дескрипторов** — они **не при чём**: `0x6eb888` вызван нулевой базой кучи (Q1), а не флагами ресурса. Flags влияют на tiling/compression/size текстур, что важно для рендера и `GetResourceAllocationInfo`, но не для аллокатора дескрипторов.
- **Рекомендация:** оставьте отбрасывание как есть (оно измеренно безопасно), но проверяйте размер через `GetResourceAllocationInfo` (slot 25) с учётом console‑layout, а не флагов. Если хотите семантическую точность — транслируйте Xbox‑биты в соответствующие PC‑аналоги (например, cross‑adapter), как вы уже делаете для `HEAP_FLAG_SHARED_CROSS_ADAPTER`. Но это **не фикс стены**.

---

## Q3. PSO‑кэш (RDNA2 микрокод) vs перекомпиляция из DXIL

Ваши MEASURED‑данные в `STATUS.md` исчерпывающи и **корректны**, я их подтверждаю независимыми источниками:

1. **Кэш непригоден на PC.** `D3D12XBOX_DESERIALIZE_GRAPHICS_PIPELINE_STATE` = packet (RDNA2 pipeline config) + per‑shader `GpuInstructions` (GFX10 микрокод). Windows D3D12 драйверы отвергают сырой RDNA2 ISA **даже на AMD‑картах**, потому что требуют DXIL. PercyScarlett/VIctory/XCL решают это lifting'ом: «Raw RDNA2 ISA → Lifted HLSL → DXC → DXIL → host driver» [[57]].
2. **У тайтла нет активного DXIL→PSO пути.** Гистограмма 79038 вызовов: только `DeserializeGraphicsPipelineStateX` (slot 57/0x39, 25450×) и `SerializeGraphicsPipelineStateX` (slot 86/0x56, 50468×); **никогда** `CreateGraphicsPipelineState` (slot 10) или `CreateGraphicsPipelineStateX` (slot 60/0x3c). Т.е. тайтл на 100% зависит от кэша.
3. **Есть ли документированный путь перекомпиляции?** GDKX *определяет* `CreateGraphicsPipelineStateX` (slot 60) и стандартный `CreateGraphicsPipelineState` (slot 10), принимающие `D3D12_SHADER_BYTECODE` (DXIL). NDA‑документ «**Serialized & Derived Pipeline State Objects In‑Depth**» прямо покрывает «runtime compilation and DXIL bytecode on XBOX». Но **этот тайтл его не использует** — он шиппит прекомпилированный кэш. Доказательство обратного: Minecraft (Scarlett) шиппит DXIL, и его шейдеры «run as‑is» в PercyScarlett; для RDNA2‑тайтлов нужен lifter.
4. **Безопасен ли fallback `E_NOTIMPL` + `*out=NULL`?** Как **диагностика** — да: вы измерили, что тайтл «falls back cleanly», стена `0xf2cc4b` ушла, PSO‑кэш оказался «red herring». Контракт «при неудаче записать `*out=NULL`» разумен (тайтл не читает stale‑pointer). Но это **не рендер‑решение**: fallback не создаёт рабочий PSO.
5. **Минимальный жизнеспособный подход:**
   - **DXIL‑reuse** (как Minecraft): если в `shaders.rpf` есть host‑валидный DXIL — перехватить загрузку и собрать PC PSO через `CreateGraphicsPipelineState`. **Заблокировано**: вы измерили 0 DXIL в inflate‑пути, `shaders.rpf` = **RPF9 encrypted**, и в кэше нет DXIL‑ссылки (16‑байтовый «hash» = сигнатура микрокода). Матчить кэш→DXIL по id невозможно.
   - **GFX10 translate** (путь VIctory/XCL/PercyScarlett): RDNA2 ISA → HLSL (SM 6.6) → DXC → DXIL → PC PSO, с привязкой к cache‑записям по контексту. Это **многомесячная подсистема** (ISA‑декодер + lifter), и вы правильно её назвали «hard core». Для первого кадра её можно отложить: сначала пройти `0x6eb888` (Q1), затем placeholder‑PSO + desc‑mirror.

**Вывод по Q3:** перевод кэша «как есть» невозможен; fallback безопасен как DIAG; реальный путь — GFX10→HLSL→DXC (или взлом RPF9 + поиск DXIL). Это отдельная фаза, не текущая стена.

---

## Q4. `GetDesc` (slot 8) и инкремент (slot `0xf`): консольная раскладка против PC

**Консольная раскладка `ID3D12DescriptorHeap`** (из вашего `heapwrap.rs` vtable + подтверждение экосистемой): наследуется от `ID3D12DeviceChild` **без `ID3D12Pageable`** (нет `Evict`/`MakeResident`):

| слот | Консоль (что видит тайтл) | PC (реальная куча) |
|---|---|---|
| 0–2 | QI / AddRef / Release | то же |
| 3–6 | PrivateData / SetName | то же |
| 7 | GetDevice | GetDevice |
| **8** | **GetDesc** | Evict |
| **9** | **GetCPUDescriptorHandleForHeapStart** | MakeResident |
| **10** | **GetGPUDescriptorHandleForHeapStart** | GetDesc |
| 11 | — | GetCPUDescriptorHandleForHeapStart |
| 12 | — | GetGPUDescriptorHandleForHeapStart |

Косвенное подтверждение отсутствия Pageable‑слотов 8/9: PercyScarlett `mirror.rs` commit «queue: **drop console slots 8/9 (PC tile mappings)**» — т.е. на консоли слоты 8/9 очереди это tile‑mapping, а не Evict/MakeResident. Раскладка консоли ≠ PC в области Pageable.

**Инкремент (`0xf` = `GetDescriptorHandleIncrementSize`):**
- Консоль: **32 байта** CBV/SRV/UAV, **16 байт** sampler (PercyScarlett `desc_mirror.rs`: `step = if ty==1 {16} else {32}`).
- PC: зависит от вендора (на вашем NVIDIA Blackwell может отличаться, особенно sampler).
- Ваш `get_descriptor_increment_x` форвардит в PC → возвращает host‑инкремент. **Замер: это не меняет краш** — потому что корень не инкремент, а база=0 (Q1). После фикса базы инкремент стоит вернуть **консольный (32/16)** для title‑facing stride (тайтл делает memcpy 32‑байтных дескрипторов), а host‑кучу вести отдельно — это уже desc‑mirror.

**Правильная трансляция `GetDesc`:** вызвать PC `GetDesc` (slot 10) и записать 16‑байтовый desc тайтлу (первые 16 байт PC‑совместимы, см. Q1.2). Сейчас `heap_get_desc` не пишет ничего → тайтл читает `NumDescriptors` = мусор/0 → ёмкость аллокатора 0 → возврат 0. Это **второй компонент той же стены**.

⚠️ ABI консольного `GetDesc` (sret по значению, как PC, vs out‑параметр) проверьте по `ID3D12DescriptorHeap_Function_Table` в заголовке: `grep -n "ID3D12DescriptorHeap_Function_Table" gdkx/...d3d12_xs.h`. Код ниже предполагает by‑value sret (как PC).

---

## Q5. Часы кадров (slot 80 `WaitFrameEventX`): семантика токена/таймаута

Публичный контракт (подтверждён несколькими независимыми источниками):

- **`SetFrameIntervalX(output, interval, period, flags)`** — SDL: `(NULL, D3D12XBOX_FRAME_INTERVAL_60_HZ, allowedFramesInFlight-1, FLAG_NONE)` [[31]][[32]]; FSR3: `(dxgiOutput.Get(), 60_HZ, m_backBufferCount-1u /* Allow n-1 frames */)` [[108]]. **`period` = число кадров в полёте − 1.** Ваш `Interval{length_us, period}` это учитывает.
- **`ScheduleFrameEventX(type, offset, ancillary, flags)`** — SDL: `(D3D12XBOX_FRAME_EVENT_ORIGIN, 0, NULL, FLAG_NONE)` [[31]].
- **`WaitFrameEventX(eventType, timeout, ancillary, flags, pFramePipelineToken)`** — 6‑арная форма (включая `this`); TalonEngine/SDL: `*outToken = D3D12XBOX_FRAME_PIPELINE_TOKEN_NULL; device->WaitFrameEventX(D3D12XBOX_FRAME_EVENT_ORIGIN, INFINITE, NULL, ...)` [[92]][[90]]. **Токен — `UINT64` (`D3D12XBOX_FRAME_PIPELINE_TOKEN`)**, непрозрачный идентификатор кадра «from origin and input sampling, to presentation» (NDA‑directory) [[68]], пробрасывается через update/graphics/compute в `PresentX` (FramePacing sample) [[30]]. `NULL`‑токен = 0.

**Оценка вашего `framepace.rs`:**
- ✅ Сигнатуры слотов 78/79/80 совпадают с контрактом (6 аргументов, токен 6‑й).
- ✅ Токен как монотонный счётчик (`st.frame`, старт с 1, никогда 0) — **валидный непрозрачный токен**, если он консистентен между `WaitFrameEventX` и `PresentX` и не коллидирует с NULL. Контракт не требует конкретного значения.
- ✅ Абсолютный tick‑clock + sleep для каденса — приемлемая эмуляция для E1k.
- ⚠️ **Таймаут/возврат:** вы возвращаете `S_FALSE` при таймауте и используете флаг `TOKEN_ON_TIMEOUT=2`. Точное значение `D3D12XBOX_WAIT_FRAME_EVENT_FLAGS` и код возврата при таймауте я не смог извлечь из заголовка — проверьте `grep -n "WAIT_FRAME_EVENT" gdkx/...d3d12_xs.h` и remarks `WaitFrameEventX`. Большинство тайтлов зовут с `INFINITE` [[92]], так что для E1k это не блокер.
- ⚠️ Catch‑up эвристика (`tick -= 1` когда `wait <= limit && tick > last+1`) может дрейфовать; для первого кадра не критично.

**Вывод:** семантика в целом верна; это **не текущая стена** (краш до `firsttick`). Риски каденса реальны, но отложены.

---

## Q6. Синтез: самый вероятный корень `0x6eb888` + минимальный корректный код (топ‑3)

### Ранжирование кандидатов

| # | Кандидат | Вероятность | Почему |
|---|---|---|---|
| **1** | **`heapwrap` GetCPU/GetGPU: форвард в PC‑слоты 9/10 (`MakeResident`/`GetDesc`) + чтение out‑параметра вместо RAX → база кучи = 0** | **~70%** | Прямо даёт `eax=0` упаковщика; объясняет, почему проброс слота 15 не помог; доказано кодом `heapwrap.rs` + PC ABI |
| **2** | **`heapwrap` GetDesc ничего не пишет → `NumDescriptors`=0/мусор → ёмкость аллокатора 0** | **~20%** | Тот же файл, усугубляет #1; тайтл сайзит аллокатор по GetDesc |
| **3** | **Консольный инкремент (32/16) vs host: ёмкость = size/inc может обнулиться** | **~7%** | Менее вероятно: замер проброса слота 15 показал «без изменений»; но если host inc > console, capacity underflow |

**Явно исключены证据:** PSO‑кэш (тайтл falls back, стена ушла за `0xf2cc4b`), слот `0x85` (это `CreatePlacedResourceX`, ресурсы, не кучи), флаги `0x300000` (размещение hr=0; на аллокатор дескрипторов не влияют).

### Минимальный корректный фикс #1 (Rust, std‑only, стиль репо)

Замените три геттера в `proxy/crates/rtc-proxy/src/heapwrap.rs`. Ключ: **PC‑слоты 11/12, возврат по значению в RAX**; `GetDesc` — PC‑слот 10.

```rust
// PC ID3D12DescriptorHeap (база ID3D12Pageable): 8=Evict 9=MakeResident
//   10=GetDesc 11=GetCPUDescriptorHandleForHeapStart 12=GetGPUDescriptorHandleForHeapStart
// Консольная раскладка, предъявляемая тайтлу: 8=GetDesc 9=GetCPU 10=GetGPU (без Pageable).
const PC_HEAP_GET_DESC: usize = 10;
const PC_HEAP_GET_CPU:  usize = 11;
const PC_HEAP_GET_GPU:  usize = 12;

// 16 байт == PC D3D12_DESCRIPTOR_HEAP_DESC (первые 16 байт консольного desc PC-совместимы,
// измерено: create_descriptor_heap_x передаёт консольный desc прямо в PC CreateDescriptorHeap).
#[repr(C)]
#[derive(Clone, Copy, Default)]
struct PcHeapDesc { ty: u32, num: u32, flags: u32, node_mask: u32 }

// 8-байтовый D3D12_*_DESCRIPTOR_HANDLE возвращается ПО ЗНАЧЕНИЮ в RAX (без out-параметра).
unsafe extern "system" fn heap_get_cpu_handle(this: *mut c_void) -> usize {
    let w = &*(this as *const HeapWrap);
    let vt = *(w.real as *const *const usize);
    let f: unsafe extern "system" fn(*mut c_void) -> usize =
        core::mem::transmute(*vt.add(PC_HEAP_GET_CPU));   // было 9 (MakeResident) -> стало 11
    let h = f(w.real);                                   // читаем RAX, а не out-параметр
    log(&format!("HEAP GetCPUDescriptorHandleForHeapStart -> {h:#x}"));
    h
}

unsafe extern "system" fn heap_get_gpu_handle(this: *mut c_void) -> usize {
    let w = &*(this as *const HeapWrap);
    let vt = *(w.real as *const *const usize);
    let f: unsafe extern "system" fn(*mut c_void) -> usize =
        core::mem::transmute(*vt.add(PC_HEAP_GET_GPU));   // было 10 (GetDesc) -> стало 12
    let h = f(w.real);
    log(&format!("HEAP GetGPUDescriptorHandleForHeapStart -> {h:#x}"));
    h
}

// GetDesc: PC возвращает 16-байтовый desc по значению (sret). Rust сам выставит скрытый
// out-буфер в RCX, this в RDX. ⚠️ Сверьте ABI консольного GetDesc по
// ID3D12DescriptorHeap_Function_Table в gdkx/...d3d12_xs.h (sret vs out-param).
unsafe extern "system" fn heap_get_desc(this: *mut c_void) -> PcHeapDesc {
    let w = &*(this as *const HeapWrap);
    let vt = *(w.real as *const *const usize);
    let f: unsafe extern "system" fn(*mut c_void) -> PcHeapDesc =
        core::mem::transmute(*vt.add(PC_HEAP_GET_DESC));  // PC GetDesc = 10
    let mut d = f(w.real);
    // Если create_descriptor_heap_x транслировал console type 4 -> PC 1, верните 4 тайтлу:
    // (храните исходный console ty в HeapWrap при wrap; здесь минимально — как есть)
    log(&format!("HEAP GetDesc ty={} num={} flags={:#x}", d.ty, d.num, d.flags));
    d
}
```

В `vtbl()` оставьте `a[8]=heap_get_desc; a[9]=heap_get_cpu_handle; a[10]=heap_get_gpu_handle` (консольная раскладка для тайтла **правильная** — ошибочен был только форвард внутрь PC).

**Почему это минимально и корректно:**
- Меняет только внутреннюю трансляцию обёртки, не трогая тайтл/PC‑рантайм.
- CPU/GPU‑база становится ненулевой → аллокатор `0x6ebaa0`/упаковщик `0x320090` возвращает ненулевой handle → `test al,al` не падает → `0x6eb888` пройден.
- `GetDesc` отдаёт реальный `NumDescriptors` → ёмкость аллокатора корректна.
- Соответствует PC ABI (`GetCPU`/`GetGPU` by‑value RAX; `GetDesc` sret) и измеренной консольной раскладке (8/9/10).

**Проверка (ваш gate):** `tools/verify.ps1`, затем репро‑стек из `STATUS.md`. Ожидаемо: `HEAP GetCPU -> 0x<ненулевой>` в логе, краш `0x6eb888` исчезает, процесс живёт past `E1K firsttick`. Если после этого появится стена рендера (GFX10‑дескрипторы в PC‑куче) — это уже фаза desc‑mirror (PercyScarlett `desc_mirror.rs`: shadow‑heap + draw‑time materialization), а не текущий фикс.

### Дополнения (не блокирующие, но правильные)
- **Инкремент:** после фикса базы верните title‑facing инкремент консольным (32 для CBV/SRV/UAV, 16 для sampler), чтобы stride memcpy тайтла совпадал; host‑кучу ведите отдельно. Сейчас форвард в PC допустим для прохода стены, но не для рендера.
- **Размер таблицы:** телеметрия Scarlett‑слоёв указывает **192 слота** device vtable [[43]]; у вас `SLOT_COUNT=160`. Вызовы ≥160 уйдут за массив — латентный риск, расширьте до 192+ (не текущая стена, но дешёвая страховка).
- **`RTC_DESC_HEAP_SKIP_ASSERT`** в репро‑стеке есть, но в извлечённом коде я его не нашёл (возможно, в другой секции `devwrap.rs`) — убедитесь, что он не маскирует именно эту нулевую базу.

---

### Итог одной строкой
`0x6eb888` — это **нулевая CPU/GPU‑база дескрипторной кучи**, которую `heapwrap.rs` отдаёт тайтлу из‑за форварда в PC‑слоты `MakeResident`/`GetDesc` (9/10) вместо `GetCPU`/`GetGPU` (11/12) и чтения out‑параметра вместо RAX; плюс `GetDesc` не заполняется. Фикс — три геттера выше. PSO‑кэш, `0x85`, флаги `0x300000` и инкремент — не корень (доказано вашими же замерами). Точные имена Xbox‑битов флагов и `WAIT_FRAME_EVENT_FLAGS` сверьте локальным grep по вендоренному `d3d12_xs.h` (я пометил ⚠️ места, где 2 МБ заголовок не извлёкся дословно).
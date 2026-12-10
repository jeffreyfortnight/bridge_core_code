# SKILL.md — навык автономной работы над bridge_core

Владелец файла: агент. Этот файл — накопленное знание проекта (метод, контракты, ловушки), а не статус. Приоритеты остаются по AGENTS.md: прямое указание владельца > AGENTS.md > docs/STATUS.md > остальное. SKILL.md дополняет AGENTS.md знаниями; текущая стена и repro-стек — только в STATUS.md; история стен — в HISTORY.md. Агент обязан пополнять этот файл после каждого спринта: новый доказанный контракт — одна строка с меткой и номером P-xxxx; опровергнутое — удалять или помечать опровергнутым. Не дублировать STATUS/HISTORY и правила AGENTS.md.

## 1. Ссылки и источники

- Проект: https://github.com/jeffreyfortnight/bridge_core_code.
- Референс, указанный владельцем: https://github.com/larpcity/larp — REPORTED (внешняя проверка Qwen, нами не повторена): актуальный адрес того же community-форка (переезд с `gamingwithhomie/larp`), stock-база `1c2a608`.
- Референс, фактически читанный нами: https://github.com/gamingwithhomie/larp @ `84241f6` (GPL-3.0-or-later, read-only). Все PRECEDENT-ссылки в evidence указывают на этот измеренный коммит; номер версии в `larpcity` (v1.2.x) ничего не доказывает сам по себе.
- GDKX: доверенный локальный справочник `C:\unreal_project\GDKX` (архив 21.9 ГБ, читать свободно, не собирать). С 2026-12-10 **всё нужное вендорено в репо**: `gdkx/headers/` — полное include-дерево (1016 файлов, путь основного заголовка `gdkx/headers/Microsoft GDK/261000/xbox/include/gen9/d3d12_xs.h`), `gdkx/docs/` — документация GDK в Markdown (5885 текстовых файлов). Бинарники (.lib/.dll/.exe, сэмплы, тулы), картинки документации и `GDK.chm` не коммитятся (AGENTS §1); манифест и обоснование исключений — `gdkx/README.md`.
- Лицензии: larp — GPL-3.0, код и имена НЕ копировать, только контракты/паттерны clean-room; алгоритмы раскладки текстур — AMD addrlib (MIT, Mesa `src/amd/addrlib`) — можно reimplement с указанием provenance; байты форматов DXGI/XG — фактические данные. Карантин, лицензии чужих репо и нейтрализация их agent-файлов — AGENTS.md §7.

## 2. Рабочий цикл

Правила цикла (измерение до правки, A/B, закрытие ≥5/5, коммит и пуш) — AGENTS.md §5, единственный источник. Здесь только знание.

## 3. Протокол измерения (знание; правило — AGENTS.md §1)

- Замер идёт только одним bounded-прогоном за раз (`tools/scratch/bounded_run.ps1`). Правило
  (preflight commit ≥12 GiB, hard timeout + kill дерева, cooldown) живёт в AGENTS.md §1; здесь —
  только измеренные факты, ради которых оно существует.
- Commit возвращается за ~5 с после выхода (MEASURED); замерять commit не раньше чем через 8 с после
  выхода, иначе получишь артефакт «утечки». Дрейф ~330 МиБ/прогон — известный доброкачественный.
- Наложение двух прогонов портит evidence: в d4a последний ON предыдущей сессии и первый OFF этой
  пересеклись ~10 с на старте, поэтому preflight по stale-процессам обязателен.
- Горячие DR-точки (пример: `IMG+0x6dc20`, ~10⁶ single-step) роняют прогон и двигают стены;
  максимум 2 холодные DR-точки на прогон.
- DIAG меняет тайминг и двигает стены: выводы о стенах — только по production-стеку без DIAG.
- Сборка перед каждой серией; логировать mode флагов в каждом прогоне (ловушка stale-DLL: прогон ушёл
  в Legacy и был исключён из evidence). Окружение runner: дедуплицировать `http_proxy`/`HTTP_PROXY`
  (иначе `Start-Process` падает на case-insensitive словаре среды).

## 4. Диагностика: инструменты и правила

- Неинвазивно: DR0–DR3 + VEH.
- VEH-ветки: AV, `0x80000003` (int3-ассерты), `0x80000004` (single-step/DR). Никогда не глотать исключение тайтла — `EXCEPTION_CONTINUE_SEARCH`; для DR-хита — `CONTINUE_EXECUTION`, Dr6 обнулять через ContextRecord.
- DR: exec BP len=00; write-watch R/W=01, len 10=4B/11=8B, адрес выровнен; local enable биты 0/2/4/6 Dr7 (при потере хитов — global 0x2/0x8/0x20, зафиксировать); чужой Dr7≠0 — не воевать, пропустить поток; одноразовый DR2 на адрес возврата ловит `eax` после вызова.
- int3 сразу после `jmp` — ловушка «сюда не ходим», не проверка значения. «Возврат 0» может быть нормой для void/BOOL — проверить, потребляет ли вызывающий возврат как указатель, прежде чем считать фейлом.
- Полезные офлайн-инструменты: `tools/disasm.py` (границы функций из `.pdata`), `tools/resolve_rva.py` (/MAP), `tools/scatter_race.py`, `tools/scratch/create_ab.py`, страничный ledger, `dmp_exc.py`.

## 5. Доказанные контракты ABI (пополнять агенту)

Объектная модель:
- Консольный объект = указатель на таблицу функций в `+0` (`m_pFunction`), не COM-vtable (MEASURED, GDKX). Полная кумулятивная таблица устройства = **139 слотов (0..138)**, MEASURED парсом `tools/table_map.py` по `d3d12_xs.h` (A4; каждая `DeviceN_Function_Table` повторяет предыдущий префикс, парсер это проверяет и падает при расхождении):
  - база 0..82 (83 слота, `D3D12Device_Function_Table`);
  - Device1 +83 `CreatePipelineLibrary`, 84 `SetEventOnMultipleFenceCompletion`, 85 `SetResidencyPriority`;
  - Device2 +**86 (`0x56`) `CreatePipelineState`**;
  - Device3 +87 `OpenExistingHeapFromAddress`, 88 `OpenExistingHeapFromFileMapping`, 89 `EnqueueMakeResident`;
  - Device4 +90..95 (`CreateCommandList1`, `CreateProtectedResourceSession`, `CreateCommittedResource1`, `CreateHeap1`, `CreateReservedResource1`, `GetResourceAllocationInfo1`); Device5 +96..104; Device6 +105 `SetBackgroundProcessingMode`; Device7 +106..107; Device8 +108..123; Device9 +124..126; Device10 +127..129;
  - Device11 +130 `CreateSampler2`, 131 `EnableLiveDebuggingX`, 132 `ReportGpuHaltX`, **133 (`0x85`) `CreatePlacedResourceX1`**, 134..138 (`CreateComponentPlacedResourceX2`, `IsLiveDebugServerActiveX`, `RehydrateRaytracingAccelerationStructureX`, `ValidateAccelerationStructureBuildDescCrc32X`, `QueryBVHStatsCPUX`).
- Старые лейблы ОПРОВЕРГНУТЫ (A4): «`0x56` = UNKNOWN/Serialize» (Serialize — 56/`0x38`, Deserialize — 57/`0x39`, `CreateGraphicsPipelineStateX` — 60) и «`0x85` = OpenExistingHeapFromAddress» (это 87).
- `CreatePlacedResourceX1(pDevice, ResourceLocation VA, pDesc D3D12_RESOURCE_DESC1, InitialLayout D3D12_BARRIER_LAYOUT, pClear, riid, ppv)`: 4-й аргумент — **barrier layout**, не RESOURCE_STATES. «console states 0x3/0x6» из P-0032 — это `UNORDERED_ACCESS`/`SHADER_RESOURCE` layout'ы. Создание всё равно всегда в COMMON (P-0032), поведение не менялось. Полный DESC1 = 72 байта, но первые 56 layout-совместимы с DESC — читаем 56 (`SamplerFeedbackMipRegion` игнорируется).
- `IMG+0x5707b8c` (P-0061, MEASURED, статика + дамп):
  int3 после **failed create** `IMG+0x34beb0`, а не пустой lookup. `rsi` — не ключ хэш-таблицы, а предыдущее значение глобального слота тайтла `IMG+0x84dcbf0`; после успеха результат сохраняется туда же. Глобальные слоты пишутся только кодом тайтла и инициализацией, НЕ out-параметрами устройства. Гипотеза «наш отказ на слоте 86 даёт NULL-ключ и этот ассерт» опровергнута: в сохранённом прогоне с ассертом вызовы 86 идут на другом стеке. Причина ассерта UNKNOWN; P-0062 не реализован без вердикта.
- B1/B2 (MEASURED): та же цепочка failed-create вызывает только ресурные слоты 133/127/108, НЕ PSO
  (V-B). Per-thread ring `RTC_DIAG_PSO_THREAD` (8 записей, один TLS-store на вызов, дамп ОДИН раз из
  VEH на стене) — единственный способ доказать same-thread причинность; глобальный ring P-0061 её
  не даёт. На стене `0xabfe1b` ring заканчивается слотом `0x6c out=0xffffffffffffffff`.
- Слот 108 `GetResourceAllocationInfo2` (B3, MEASURED): PC отдаёт `SizeInBytes = u64::MAX` через
  SRET; тайтл проверяет `cmp dword [size+4],0` и ассертит. Контракт-перевод — НЕ.forward poison,
  а layer-модель; gated `RTC_ALLOC2_NO_POISON` (позже промоутнут в PROD-стек, см. FLAGS.md/STATUS; `-NoAlloc2NoPoison` — A/B-контроль старого пути).
- Слот 133 `CreatePlacedResourceX1` (B4, MEASURED): консоль резервирует VA (`MEM_RESERVE`,
  protect=0) и мапит страницы позже. Принимать reserve можно, но PC `OpenExistingHeapFromAddress`
  требует доступных страниц: одно 64 KiB `MEM_COMMIT/PAGE_READWRITE` окно по VA
  (`RTC_SLOT85_RESERVE_COMMIT`) снимает отказ. Оба gate позже промоутнуты в PROD-стек (FLAGS.md/STATUS); в ON-прогонах старые стены = 0,
  новая стена `IMG+0x14a6390` (PC отклоняет committed 3D-текстуру, точное поле UNKNOWN).
- Анти-паттерн (B4, MEASURED): debug layer уводит ассерт на `IMG+0x247af2d` и не даёт вердикта;
  снятие UAV или DS у 3D-текстуры либо не меняет стену, либо ломает игру до первого тика.
  Такой «похожий на правду» фикс удалён, а не оставлен default OFF.
- C1 (MEASURED, локальный PC-проб без тайтла): точный вердикт для 3D 768x768x6 R16_TYPELESS —
  PC отвергает DS|UAV (0x6) при любом initial state; DS-only (0x2) отвергает state 0x8 и
  принимает 0 / 0x10 / 0x400. Перевод (C2): снимать UAV ТОЛЬКО у DS-ресурса и легализовать
  committed state 0x8 -> 0x10; гейт `RTC_SLOT85_DEPTH_UAV_XLAT` (промоутнут в PROD-стек; `-NoDepthUavXlat` — A/B).
  Локальный проб — предварительный шаг для desc-вердиктов: sanity-контроли обязаны дать S_OK,
  иначе чини калибровку (слот 27, IID_ID3D12Resource, node masks 1/1, ROW_MAJOR для буферов).
- PRECEDENT larp `twin_texture` (GPL, только контракт): для flags==6 нужен UAV-only colour twin
  в typeless-семействе (R16 для 16-bit depth), те же размер/mips/slices, copy между depth и twin
  на barrier'ах. Это подсистема рендера P1b/E2; для E1k достаточно успешного create.
- C4: thread start-адреса из дампа нужно сопоставлять со списком модулей **целевого** процесса
  (`TH32CS_SNAPMODULE` в лаунчере), а не `GetModuleHandleExW` в собственном процессе.
- D1 (MEASURED локальным PC-пробом `heap_open_probe`, sanity S_OK): PC `ID3D12Device3`
  `OpenExistingHeapFromAddress` = **слот 48**, НЕ консольный 87 (87 — из console table_map;
  старый вердикт «_reserve вообще не открывается» был артефактом вызова за пределом vtable).
  API открывает ТОЛЬКО всю committed private `PAGE_READWRITE` базу аллокации: pure reserve и
  reserve+64K-окно дают `0x80070057`, полный commit всей области — `S_OK` (docs/evidence/d1/).
- D2 (MEASURED статика, образ READ ONLY): `IMG+0x2474606` — abort/terminate-репортер, а не
  create-ассерт; первая проверка (`IMG+0xa943999 == 1`) в BSS без найденного writer в `.text`,
  поэтому int3 срабатывает при первом же вызове. Вызовы идут через runtime-resolved слот API
  (статически в нём имя `SetUnhandledExceptionFilter`). Стек: deferred-release drain
  `IMG+0x2474740` -> контейнерная проверка `IMG+0x4fb0ad0` -> abort. Причинный триггер V-C.
  Консольный queue-слот **0x23 = ExecuteCommandLists2X** (`Count`, `ppCommandLists`, `Token`,
  `Flags`; void, GDKX `d3d12_xs.h`); PC-эквивалента у frame-pipeline token нет (PRECEDENT larp
  `queues.rs`: обычный PC `ExecuteCommandLists`). Слот 0x23 никогда не зови «unknown» — имя
  подтверждено заголовком (docs/evidence/d2/).
- D4b (MEASURED, ОПРОВЕРГНУТО): консольный queue-слот `0x23 ExecuteCommandLists2X` НЕ является
  причиной `IMG+0x2474606`. Gated-перевод в обычный PC `ExecuteCommandLists` (токен и флаги
  `NO_SWITCH_BUFFER`/`CHAIN_SEGMENTS` не эмулируются) не снял стену ни в одном прогоне и в 3/3
  чистых ON вернул закрытый guard `IMG+0x1d52fa1` (placed 3 вместо 226). Код и флаг удалены,
  «на всякий случай default OFF» не оставлять. Причинный триггер abort'а остаётся V-C
  (docs/evidence/d4b/).
- B2/J4b (MEASURED, ОПРОВЕРГНУТО повторно, `docs/evidence/b2-ecl2x/`): контракт `0x23` измерен
  (GDKX `d3d12_xs.h`: Token=u64, Flags NONE=0/NO_SWITCH_BUFFER=1/CHAIN_SEGMENTS=2; факт:
  count∈{1,2}, flags∈{0,3}, token монотонный парами 1→276). Верный перевод (unwrap → PC
  slot 10 + fence Signal(token)) всё равно в 5/5 ON оживляет `0x1d52fa1` и роняет placed
  226→3 (OFF 3/3 — стена та же, guards 0): блокер — исполнение консольного содержимого списков
  на PC (P1b), не token/flags. Гейт, флаги `RTC_DEV_ECL2X`/`RTC_DIAG_ECL2X_ARGS` и свитчи
  раннера удалены тем же шагом. Queue-слоты по заголовку: `0x1f`=CopyPageMappingsBatchX,
  `0x20`=PresentX, `0x22`=Signal2X, `0x23`=ExecuteCommandLists2X.
- D3 (MEASURED): `RTC_DIAG_PSO_THREAD` — DIAG-hot per-thread ring; на стене печатает
  `PSO THREAD WALL ... ring:[...]`. Слот 133/0x85, 0x6c, queue 0x12/0x13 и view-слоты
  17/18/19 видны в ring; failing 0x85 теперь тоже note-ится. Стены семейства heap/create
  подтверждены на потоке стены; для 0x2474606 причинность пока не доказана (docs/evidence/d3/).
- E1–E4 (MEASURED, docs/evidence/e1..e4): abort `IMG+0x2474606` срабатывает, когда
  `[результат vtable slot 12] == -1` (-1 = sentinel невалидного состояния). Объект берётся НЕ напрямую
  из 2-entry ring `IMG+0x75ddb60` (там маленькие tagged-handle), а через таблицу `IMG+0x68929d0[tag]
  -> [+0x10]`; `IMG+0x10a330` — comparator `unsigned >=`, НЕ deleter; `IMG+0x10a2a0` — сборщик
  0x38-байтного context. Cold-дамп `RTC_DIAG_DRAIN_CTX` (DIAG-cold, default OFF, `-DiagDrainCtx`) в VEH
  читает ring/bucket/verified/slot12/rdi и наш release-ring, НЕ вызывая slot 12. Замер: verified
  object и его slot12 — в `d3d12_xs.dll` (наш), `[rdi]=-1`, но в 16 последних Release того же потока
  этого объекта нет. Keepalive A/B (`RTC_OBJ_RELEASE_KEEPALIVE`) 0/3 ON снимает стену при 3/3
  идентичных OFF → преждевременный free НАШИМ `Release` ОПРОВЕРГНУТ; гейт и код удалены.
  Причина `-1` остаётся V-C; следующий шаг — назвать slot-12 функцию и источник её состояния.
- F1–F3 (MEASURED, docs/evidence/f1..f3): console Fence vtable slot 12 = **`GetGpuAddressX`**
  (GDKX `D3D12Fence1_Function_Table`: Pageable 8 + Fence 3 + GetCreationFlags 11 = 12), возвращает
  GPU-видимый адрес значения fence. Наш `objwrap::fence_get_gpu_address` отдаёт CPU-указатель на
  `AtomicU64`-зеркало и запускает 500 мкс poller (`GetCompletedValue`, PC slot 8). Имя slot-12
  функции резолвится однозначно через `tools/resolve_rva.py <d3d12_xs.dll.map> <slot12fn - module_base>`;
  `verified_vt` при этом попал в `objwrap::TABLES[2]` (Fence). In-game дамп подтвердил `kind=2`.
  F2: `mirror_poller` пишет `-1` в зеркало, потому что PC `GetCompletedValue` на shared fence
  тайтла возвращает `u64::MAX`; локальный PC-проб на свежем fence даёт 0/7, PC-слоты 8/10 верны.
  F3: старое подавление `-1` оставляет зеркало валидным (`0x356`), но стена остаётся 12/12 —
  вывод «зеркало не сравнивается» из F3 НЕ следует.
- G1–G3 (MEASURED, docs/evidence/g1..g3): `0x10a2a0` сохраняет `rdi` (push/pop), поэтому после
  `call [vtable+0x60]` compares `mov rdx,[rdi]`; ветка A = `cmp rdx,-1; je 0x4fb0e24`, а
  `0x4fb0e24` — `call abort_thunk` (возврат `0x4fb0e29`). `rdi=0x99c` на int3 — LIVE-регистр,
  испорченный репортёром (его тело перезагружает rdi в `0x247452e`), читать его как сравниваемое
  значение ЗАПРЕЩЕНО. G2: холодный DR0 на `0x4fb0e24` (DIAG `RTC_DIAG_VERIFY_CTX`, default OFF,
  арминг только из verifier `IMG+0x4fb0aef`) поймал `rdx=-1`, `rdi=` наше зеркало, `[rdi]=-1`
  ДО репортёра; F3-дамп `0x356` был позже (гонка). Смещения CONTEXT AMD64 из winnt.h:
  DR0=0x48 DR6=0x68 DR7=0x70 RDX=0x88 RSI=0xa8 RDI=0xb0 **R12=0xd8 R14=0xe8** RIP=0xf8
  (`0xd0` — это R11, не R14). G3: gated `RTC_FENCE_MIRROR_MONOTONIC` (S4, 2026-12-09: промоутнут в PROD-default ON как честный консольный контракт; `-NoFenceMonotonic` — A/B-контроль старого пути)
  убирает ветку A (DR вооружён, branchA-хитов 0), но тот же int3 `0x2474606` теперь идёт через
  `IMG+0x4e9b68d <- IMG+0xba37bd` с `DXGI_ERROR_DEVICE_REMOVED (0x887a0005)`; источник HRESULT
  UNKNOWN. Console queue `Signal2X` (0x22) — ДРУГОЙ метод, чем опровергнутый `ExecuteCommandLists2X` (0x23).
- H1–H2 (MEASURED, docs/evidence/h1..h2): `DEVICE_REMOVED (0x887a0005)` и fence `GetCompletedValue=-1`
  — следствия более ранней потери PC-устройства, а не два независимых корня. Холодный `GetDeviceRemovedReason`
  на стене дал **реальную** причину `DXGI_ERROR_INVALID_CALL (0x887a0001)`; `0xba37b1` — это PC
  `ID3D12Resource::Map` (vtable slot 8; `d3d12.h`: IUnknown 0-2, Object 3-6, DeviceChild 7, Map 8),
  только репортёр ошибки, чинить его ЗАПРЕЩЕНО. `IMG+0x4e9b660` абортит на HRESULT-ы из набора
  `0x08000007` по индексу `hr + 0x7785fffb <= 0x1b`. DIAG `RTC_DIAG_DEV_WATCH` (default OFF,
  `-DiagDevWatch`) — один 200 мс poller, logs только первый переход `0 -> nonzero`; process-wide
  GPU-ring держит EXEC/SIG/WAIT/FALLBACK/SUBST (SIG/SUBST-бёрсты сливаются). Замер: DEVLOST
  `reason=0x887a0001` через ~24 с после firsttick; SUBST-PSO до firsttick, D4a committed fallback
  ~10 с до потери, EXEC на очереди нет (тайтл не вызывает наш PC ExecuteCommandLists). Корень
  (VA-mismatch vs невалидный PC-вызов) **НЕ доказан** — H3-фикс без следующего измерения писать нельзя.
- I1–I2 (MEASURED, docs/evidence/i1..i2): `RTC_D3D12_DEBUG=2` (`-InfoQ`, breaks cleared) + `-DiagDevWatch`
  непрерывно дренирует PC info queue; слоты те же, что в `log_info_queue` (count=8/get=5/clear=4),
  `D3D12_MESSAGE`: Severity@4, ID@8, pDescription@16, len@24 (GDKX `d3d12_xs.h:29661`). Тексты
  ERROR называют реальные невалидные вызовы (`CreateComputePipelineState` root-sig mismatch,
  `CreatePlacedResource` swizzle/MSAA/cross-adapter), **но** debug layer уводит Endpoint от
  `DEVLOST` к уже известному `0x247af2d`/`0x87d`, поэтому «ERROR до DEVLOST в том же прогоне»
  не получен и причиной `0x887a0001` эти тексты не объявлены. `GetGPUVirtualAddress()==0` у
  текстур — норма (GPU VA есть только у буферов), D4a-фолбэк за ~10 с до потери — текстура,
  гнаться за `gpu_va=0` не надо. A/B `-NoSwizzle` на боевом стеке: `DEVLOST reason=0x887a0001`
  повторяется → swizzle не достаточная причина. `-NoComputePso` не даёт firsttick → не валидный
  OFF-контроль для этой фазы. Вывод: гейт/фикс без сохранения_endpoint-измерения писать нельзя.
- J1 (MEASURED, docs/evidence/j1): `RTC_DIAG_PC_RING` (`-DiagPcRing`) — atomics-only кольцо
  1024 PC-вызовов + отдельное кольцо 64 create с **снимком desc в момент вызова**. Дамп-время
  читать desc по указателю нельзя: стек уже перезаписан (получил все нули). 0x12/0x13 view-флуд
  вытесняет create из общего кольца — поэтому отдельное кольцо и note в override-функциях
  (они не проходят через `fwd_common!`). На боевом стеке без debug layer перед `DEVLOST` нет
  невалидного forwarded PC-вызова: последние — view-создания в мс `DEVREMOVED`, а последний
  `0x85` приходит ПОСЛЕ int3 с `hr=0x887a0005` (репортёр). За строку до стены — `OBJ QUEUE
  slot=0x23 ... E_NOTIMPL` (D4b простой PC-submit опровергнут). Ранние INFOQ-ошибки ≠ причина
  поздней потери; PC-ring сам по себе прямых вызовов resource/heap не видит.
- J2 (MEASURED, `docs/evidence/j2/summary.md`): `RTC_DIAG_RES_WRAP` (`-DiagResWrap`) хукает
  **реальный** vtable-указатель resource/heap в out-параметрах (не подменяет объект): 714 прямых
  вызовов за ON-прогон, V-DIRECT-дыра реальна. Первая (и единственная до потери) HRESULT-ошибка
  в 5/5 ON: `ID3D12Resource` slot `0x8 Map`, `hr=0x80070057`, `Subresource=0`, caller
  `game_scarlett_master.exe+0x5121894`, на двух D4a committed-fallback текстурах #26/#27; через
  ~0.84-0.91 с после `firsttick` и за ~20-22 с до `DEVREMOVED reason=0x887a0001`. canary/high/no-orig
  = 0, стена и guards не изменились (3/3 OFF vs 5/5 ON). Причинность `Map -> 0x887a0001` НЕ
  доказана (другой HRESULT и ~20 с тишины): нужен отдельный gated A/B фик мэппимого backing.
- J3a (MEASURED, `docs/evidence/j3/summary.md`): отдельный `exec_ring` N=64 с monotonic seq
  (`RTC_DIAG_DEV_WATCH`, default OFF) снимает вытеснение EXEC из общего 16-слотового gpu_ring.
  В 5/5 ON-прогонах с `-DiagDevWatch -DiagResWrap` дамп `DEVLOST` содержит `execs:[(empty)]`:
  наш PC `ExecuteCommandLists` (queue slot 0x0a) до потери не вызывался, поэтому назвать
  forwarding-submit нельзя. Синхронный `GetDeviceRemovedReason` после submit (§1.3 ТЗ) не
  добавлен: проверять нечего, а пертурбация запрещена без сохранения endpoint. Ведущий
  кандидат — асинхронный fault вне обёрнутой PC-очереди, включая консольный slot 0x23
  (`E_NOTIMPL`) и D3D12Core. Причинность device-loss измеряется на unperturbed стеке; debug
  layer (`RTC_D3D12_DEBUG=2`) уже MEASURED уводит endpoint на `0x247af2d`/`0x87d` — включать
  вслепую запрещено. Утверждение, что J2-логи содержат `recent_gpu`, REFUTED
  (MEASURED: 0 совпадений в 5 логах); не источник данных.
- Map на DEFAULT-хэпе (MEASURED чтением `committed_from_desc` + J2): D4a fallback-текстуры
  создаются с `heap_props=[1,0,0,0,0]` (GPU-only DEFAULT), а консоль мэпит unified memory;
  PC `Map` slot 8 отвечает `0x80070057`. Корректный PC-перевод — staging + `WriteToSubresource`
  (бит-точно, без потери качества), но применяется только под gated A/B J3b; fake `S_OK`
  запрещён.
- J2-ловушка (MEASURED `j2-reswrap-on0-wrapper-crash`): отдельный фейковый `ResWrap` объект,
  отданный тайтлу, уходит в PC `CreateUnorderedAccessView` и AV'ит на `IMG+0x1cf336c` до firsttick.
  Resource/heap — объекты памяти, у них нет `D3D12XboxPutBuffer` inline-области; безопасен только
  in-place hook реального vtbl. Для command-list объектов требование полной inline-области (P-0059)
  остаётся в силе.
- Объект командного списка (`d3d12_xs.h`, MEASURED P-0059): `m_pFunction` +0x00, bits +0x08, `m_RefCount` +0x0C, `m_Type` +0x10, `m_Putter` +0x18 (5×u64), `m_Reserved2[64]` +0x40, `m_cpuState` +0x140, `m_GraphicsRootPacketHeader[128]` +0x144, `m_ComputeRootPacketHeader[128]` +0x344, `m_GraphicsPSOShadow[8]` +0x544. Наша книга — ЗА консольной областью (+0x968); `RTC_DEV_CMDLIST_LAYOUT=1` (промоутнут в PROD-стек; `-NoCmdList` — A/B на старую 0x38-обёртку).

Дескрипторные кучи и память:
- Дескрипторная куча тайтла = его собственная обнулённая память; расширенный desc: за 16-байтным desc следует `Placement{address,size}`, распознавание строго `size == count*32` (первая CBV_SRV_UAV-куча; у остальных хвост — мусор стека). CPU=GPU=обычный адрес начала (PRECEDENT larp descriptor.rs; MEASURED у нас). Инкременты консоли: views=32, samplers=16; форвард PC-инкремента — неверный контракт.
- Heap-обёртка: GetDesc=слот 8, GetCPU=9, GetGPU=10; конвенцию обёртка→тайтл не менять (подтверждена P-0028).
- COM-ownership: кэш владеет своей ссылкой (AddRef при записи); per-call Release не должен снимать ссылку кэша; D3D12Core переиспользует освобождённые объекты — GetDesc по stale-указателю показывает чужую кучу (P-0041/42, закрыто).
- OpenExistingHeapFromAddress открывает ВСЮ базу аллокации; открытие на каждый placement исчерпывает бюджет PC-куч (37 куч → E_OUTOFMEMORY). Кэш по базе аллокации `RTC_SLOT85_HEAP_CACHE=1` — в repro-стеке (P-0039/42). Долг: полное освобождение куч для длинной сессии (PRECEDENT larp heaps.rs — release по refs).
- CreatePlacedResourceX1 (device slot 133/0x85, A4 MEASURED): создавать ВСЕГДА в COMMON; непередаваемые текстуры — в committed pool (P-0032).
- XMemMapPhysicalPagesScatter: нулевой массив страниц = clear/unmap, не ошибка; смешанный массив (нули+страницы) обрабатывается mixed-флагом P-0051 (имя — в таблице флагов STATUS). Placeholder освобождать через `VirtualFree(MEM_RELEASE|MEM_PRESERVE_PLACEHOLDER)`; последнюю страницу большого placeholder нельзя расщепить — пересобирать одностраничный; партию откатывать целиком (P-0034). `UnmapViewOfFile` оставляет MEM_FREE без placeholder — нельзя.

XG-компьютер (`xg_xs.h`, доверенный):
- 14 слотов: 0 AddRef, 1 Release, 2 GetResourceLayout(HRESULT, заполняет XG_RESOURCE_LAYOUT), 3 GetResourceSizeBytes(UINT64), 4 GetResourceBaseAlignmentBytes(UINT64), 5 GetMipLevelOffsetBytes(UINT64), 6 GetTexelElementOffsetBytes(UINT64), 7 GetTexelCoordinate(HRESULT), 8 CopyIntoSubresource(base, Plane, Subresource, linear, RowPitch, SlicePitch), 9 CopyFromSubresource(+Sample), 10 GetResourceTiling(+0x50), 11 GetTextureViewDescriptor, 12 IsTiledResource(bool), 13 GetSwizzlePatternInfo.
- Тайтл вызывает только слоты 1, 2, 8, 10 (MEASURED P-0050, 261 вызов/прогон).
- UINT64-слоты не должны возвращать HRESULT-яд `0x80004001` (дефект реален, но к стенам не относился; исправлен в full).
- XG_PACKED_MIP_DESC: потребитель отклоняет `standard >= 7`; корректное разделение для текстур тайтла `standard=1 / packed=8` (MEASURED P-0050/51, закрыло hash-стену 0x51fbd71). `XG_PACKED_TILE = 0xffffffff`.
- KNOWN ДЕФЕКТ, не исправлен: слоты 8/9 `copy_linear` делает линейный memcpy, игнорируя Plane/Subresource и тайлинг; слот 9 неверной арности. Чинить ТОЛЬКО при измеренной причинности (PRECEDENT для фикса: larp-formats Layout::tile/detile, addrlib MIT).

Форматы и раскладка (factual, XG_FORMAT == DXGI):
- Байты/блок: 1..4→16; 9..18→8; 19..22|44..47→4(+stencil-плоскость); 23..43|67|87..93|116|117→4; 48..59|85|86|115→2; 60..65→1 (65=A8_UNORM); 70..72|79..81→8 блок 4×4; 73..78|82..84|94..99→16 блок 4×4; 113/114, 116–120, 189–191 добавлены P-0054 (118=D16_UNORM_S8_UINT). Отсутствующий формат → честный отказ, не выдуманные 4 байта.
- Аспект tile — addrlib ComputeThinBlockDimension, не «128 блоков в ширину»: BC1/64KB=512×256 текселей, RGBA8/64KB=256×256. Swizzle = `layout & 0x1f` (XG_TEXTURE_LAYOUT = 0x100|swizzle).
- Device slot 25 GetResourceAllocationInfo: старший dword SizeInBytes должен быть 0, alignment 0x1000; полнота таблицы форматов критична (P-0054 закрыла 0x344196).

Прочее:
- `0xffffffff00000000` / `0xffffffff00000001` — константы «несвязанный дескриптор», которые строит сам тайтл (449 movabs в .text), НЕ возврат аллокатора и не наш баг сам по себе.
- DXIL через наши хуки НЕ течёт (MEASURED: `RTC_DXIL_DUMP` + ReadFile-хук -> 0 блобов; RPF9 зашифрован, декод внутри игры). Хуки ReadFile и `dxil_capture` удалены в A2 как опровергнутая диагностика на горячем пути; знание сохранено здесь, код не восстанавливать без нового измерения.
- Тайтл часто не проверяет NULL/failed create: наш слой не имеет права возвращать NULL/false там, где контракт ожидает объект (цепочка 0x6eb888).
- Аудио one-shot init latch (TLS +0x1440/+0x1438): фейл create оставляет latch → ассерт 0x1d52fa1 (P-0032).
- Командный поток тайтла (`IMG+0x56a20`, MEASURED P-0056/P-0059): объект, который тайтл берёт из `[ctx+0x127c8]`, он сам использует как писатель 16-байтных записей — `m_Putter.m_pCurrent` +0x18 (курсор), `m_Putter.m_pLimit_Draw` +0x28 (конец блока), `m_cpuState` +0x140/+0x141/+0x143 (флаги), рост через слот 14 таблицы функций (`[vtbl+0x70]` = `Dispatch`). Проверок `0`/`-1` нет, только беззнаковое `cmp cursor,[+0x28] / jb`, поэтому `-1` туда не попадает никогда. Inline-путь `Dispatch` пишет 4 dword: `D3D12XBOX_PACKET_DISPATCH` 0x4002c400 (или `..._NO_SHMEM` 0x4002e800|wave32<<2) + три счётчика групп = ровно 16 байт; иначе — out-of-line вызов таблицы. Записи вида `0x4002c400` / `0x4002e800|bit` — type-1 заголовки, не указатели. Фикс P-0059: держать `put/limits = 0`, тогда все команды идут out-of-line таблицей (MEASURED: `Dispatch` приходит как вызов слота 14 с аргументами), а объект несёт полную консольную inline-область. `access=read target=-1` в VEH — остаток `CR2` при non-canonical `#GP`, а не sentinel: не читать его как значение поля.

## 6. Типичные ловушки (чек-лист перед фиксом)

- Яд `0x80004001` в UINT64-возвратах; линейный memcpy вместо tile/detile; отсутствующий формат в таблице байт.
- Per-call Release кэшированного COM-объекта; новая куча на каждый placement.
- Прогон на stale DLL (mode=Legacy) — исключать из evidence; verify+сборка перед серией.
- DIAG двигает стены; горячий DR роняет прогон; массовый DR вешает машину владельца.
- Замер commit сразу после выхода — артефакт «утечки»; ждать ≥8 с.
- Старые подписи слотов из STATUS не принимать без сверки с заголовком.
- «Возврат 0» не считать фейлом без проверки потребления возврата.
- Не чинить горячий путь без измеренной причинности.
- Обёртка меньше публичной inline-области консольного объекта — порча кучи (P-0059: 0x38-байтный `ObjWrap` под `List` дал `IMG+0x56b69`). Для resource/heap inline-области нет, но фейковый указатель всё равно unsafe (J2 AV на `IMG+0x1cf336c`): хукай реальный vtbl in-place.
- `Map` на DEFAULT (GPU-only) ресурсе = `E_INVALIDARG` (J3b, MEASURED). CPU-перевод невозможен на этих текстурах: `ReadFromSubresource`/`WriteToSubresource` дают `0x80070057` при верном footprint, а `CreateCommittedResource` на UPLOAD-heap отвергается 474/474 (`0x80070057`). Честный путь — copy-queue upload (UPLOAD-buffer + `CopyTextureRegion` + fence), а не CPU `Map`; `S_OK` без реального коммита запрещён (AGENTS §1).
- Device loss не привязан ни к одному форварднутому submit (J3a: `exec_ring` пуст 5/5) и не к `Map` (J3b: PC `Map` не выдавался, стена та же 9/9). Слот `0x23` как кандидат ОПРОВЕРГНУТ (J4b/B2: верный PC-перевод с токеном всё равно оживляет guard; блокер — содержимое списков, P1b). Остаётся async fault вне wrapped PC queue; инструмент там пертурбирует, поэтому только с сохранением endpoint.
- J4 (MEASURED, `docs/evidence/j4/summary.md`): `cpp_throw_trace` уже декодирует `obj_plus8` (u64; low32 = HRESULT `_com_error`, high32 — следующее поле, не часть HRESULT), `type0` и bt — анализировать офлайн (`tools/throw_report.py`), не считать «unexplained» и не плодить кольца. Факт: 1452–1464 `CPPTHROW code=` линий/прогон на 6 VEH-хендлеров (физических в границах [253–260, всего], не 32); единственный тип `.?AV_com_error@@`, бросается и ловится внутри D3D12Core/d3d12; `0x887a0001` отсутствует, `0x887a0005` — пост-loss симптом (в `j3-exec{2,3}` все после `DEVREMOVED`). Throw-причина опровергнута без нового запуска; SEH-щит (ветка C) не обоснован.
- Debug layer именует невалидные вызовы, но сдвигает endpoint (I1/I2, `IMG+0x247af2d`). Не включать вслепую: сначала доказать, что endpoint сохранён, иначе вердикт невалиден.
- J5 (MEASURED, `docs/evidence/j5/summary.md`): DRED на этой машине недоступен — Settings QI `E_NOINTERFACE` (офлайн-проб `tools/scratch/dred_probe.rs`, System32 d3d12 26100), crumbs/pagefault `0x887A0004` на стене и во всех ретраях поллера; Agility не спасает (нужны экспорт SDK-версии у exe тайтла + папка `D3D12\` рядом, а образ read-only). Утечки настоящего девайса/очереди через GetDevice/QI опровергнуты; J1 воспроизведён на текущем стеке. Причина `0x887A0001` остаётся UNKNOWN; следующий инструмент — HRESULT-capturing create ring.
- J6 (MEASURED, `docs/evidence/j6/summary.md` + S8): checked-create ledger чист, кроме последних create у стен; PC отвергает непустой OptimizedClearValue для fmt53-класса синхронно `E_INVALIDARG` (офлайн-проб `tools/scratch/ds2048_probe.rs`: любой clear на fmt53 → `E_INVALIDARG`, depth fmt40+clear40 принят) → committed-пути retry один раз без clear (`RTC_DEV_CLEAR_RETRY`).
- J7 (MEASURED): debug layer (`RTC_D3D12_DEBUG=2`/`-InfoQ` и режим 1) сдвигает endpoint на `IMG+0x247af2d` и умирает ~2.5 с до маркерной фазы; INFOQ — невалидный инструмент для `0x887a0001`.
- J8 (MEASURED): консольный слот 19 UAV — `counterResource` ПЕРЕД `desc` (GDKX `d3d12_xs.h`), у PC наоборот; форвард с чужим порядком снимал устройство, даже исправленный порядок крашит init на обратном чтении PC-дескрипторов → создание UAV на PC НЕ форвардится (`RTC_DEV_UAV_ARGS=1`), дескрипторы остаются занулёнными до P1b.
- J9f (MEASURED): маркерный int3 `IMG+0x131a2ad` — checker A/B вернул false, int3, затем jmp на success-путь метки узла; пропуск по шаблону (`RTC_MARK_SKIP_ASSERT`, хвост `e8 45 b2 ba 03 eb e0`). Режим возврата без метки (mode 2) умирает на той же следующей стене — метка невиновна.
- J9g (MEASURED): секционная ветка слота 133 открывала свежую PC-кучу на каждый вызов: 125 успехов на секции `0x24f4`, дальше `OpenExistingHeapFromFileMapping` = `E_OUTOFMEMORY` на каждом маркерном создании → checker false, out-слот объекта (`+0x240`) null → AV `IMG+0x501f808`. Фикс: одна переиспользуемая куча на секцию в HEAP_CACHE (ключ section|top-bit); после фикса checker S_OK (MARKDR eax=0, out записан).
- J9h (MEASURED, ОПРОВЕРГНУТО как remover для post-J9g `0x887a0001`): пропуск null-SRV, пропуск буферных SRV с NumElements=0, пропуск placed-clear, dash-аномалии представлений SRV/RTV/DSV (dim/mip/fmt-compat, верные смещения), переполнение дескрипторных куч (VIEWCAP: все dest внутри записанных куч), прямые вызовы ресурсов (RESFR чист на флипе). Флип по замороженному кольцу — после размещений слотом 133, во внутренней работе титула; причина UNKNOWN.
- J9h2 (MEASURED 2026-12-09): post-J9g `0x887a0001` (INVALID_CALL) защёлкивается через ~610-625 мс ПОСЛЕ последнего вызова устройства и последнего scatter-map загрузки; окно полностью пусто по всем каналам (полный PcRing со всеми override-слотами, REALDEV vtable-hook настоящей трубки/очередей, phys-кольцо scatter; потоки титула в ожидании по FLIPTHR). Опровергнуто: burst-размещения slot133 -> committed (гейт включён с #3901), no-swizzle раскладка размещений, все остальные классы J9h. All-committed (ноль открытий куч) конфаундится смертью на allocator-null `IMG+0x2474680` раньше флипа. Офлайн: классы дескрипторов burst на committed/DEFAULT по 120 с чисты; 3000 буферов на address-куче чисты за 180 с; placed на file-куче требует тронутых страниц + `ALLOW_CROSS_ADAPTER` (иначе синхронный E_INVALIDARG), SEC_RESERVE-секция для OpenExistingHeapFromFileMapping отказана синхронно; VirtualFree внутри живой address-кучи отказывается gle=87 и на NVIDIA. Внешняя гипотеза (REPORTED, lowtide-vi): NVIDIA держит whole-section commit-charge после FileMapping-куч даже после выхода процесса — совпадает с нашим падением free VA ~0.5-1 GiB/запуск; лечится только перезагрузкой.
- J9h3 (MEASURED 2026-12-09): HRDR DR0 на враппере `IMG+0x4e9b660` — спам-вызывающий `IMG+0x193e2e4` (checker-регион) жжёт бюджет за один тик; бюджет только по точному tid (коллизии tid&255 отключают checkpoint-поток). Офлайн-уроки: placed на file-куче требует тронутых страниц; SRV-проба на committed снимает устройство артефактом обвязки (в игре тот же вызов успешен); размерности представлений: SRV/RTV консольные (TEXTURE2D=4), DSV PC (TEXTURE2D=3). Машинный charge: FileMapping-кучи NVIDIA держат whole-section commit после выхода процесса (lowtide-vi, REPORTED) — defer8 зарядил ~5 GiB одной пробой, свободная VA упала 53->8 GiB за сессию, лечится перезагрузкой.
- J9h4 (MEASURED 2026-12-09, censusB REALDEVCOUNTS): за прогон настоящий девайс видит allocator 450, compute PSO 2742, cmdlist 625, CheckFeatureSupport 3625, desc-heap 16, root sig 106, CBV 128, SRV 7406, RTV 577, DSV 1094, CopyDescriptorsSimple 256, committed 1218, placed 4589, fence 5, cmdsig 5, queue-create 6 (только init). Checkpoint-объект ctx+0x60 — настоящий девайс D3D12Core (HRDR2: vtbl в D3D12Core, slot8fn оригинал). Все три раскладки placed (swizzle/UNKNOWN/ROW_MAJOR) флипают одинаково; all-committed (ноль OpenExistingHeap*) флипает — H1/H3 мертвы. SRV-skip и SIG-clamp гейты флип не двигают.
- J9h5 (REPORTED внешнее исследование 2026-12-09, цитаты в evidence): документированная семантика D3D12 — ошибка может защёлкиваться при наблюдающем вызове (CPUEfficiency: DEVICE_REMOVED может всплыть на Resource Creation/Map/Present/GetDeviceRemovedReason); таймерного валидатора ~600 мс не найдено; ETW-события причины удаления не существует — ETW доказывает только тайминг (Heap 72-74, BackgroundWork 132-134). Гипотеза-setter: асинхронная финализация/матурация в драйвере ~0.6 с после всплеска.
- J9h6 (MEASURED 2026-12-09): семейства PSO/SRV/Signal закрыты гейтами (subst-all флипает, SRV-skip флипает, SIG-clamp флипает); PSO-skip и cmdsig-skip конфаундятся ранним throw титула на init. ETW не содержит события причины удаления (внешнее исследование, GUID провайдеров верифицированы `logman query providers` на этой машине) — захват доказывает только тайминг BackgroundWork (task 57, IDs 132-134) и Heap (72-74) относительно защёлкивания.
- J9h7 (MEASURED ETW 2026-12-09, elevated capture by owner): в потоке провайдера Direct3D12 тихая пауза 612 мс кончается контрольной точкой; Heap-события обрываются на старте паузы; BackgroundWork у защёлкивания ноль (только init); CommandQueueStart на чекпоинте нет (создание падает до эмитта драйвера). Сеттер не оставляет следа в захваченных провайдерах. Офлайн: корректные пары root/blob для PSO вызывают C++ throw драйвера (в игре титул ловит, ~1450 throw/прогон) — replay без SEH невозможен.
- Watchdog (MEASURED статика, функция `IMG+0x2215a60`): heartbeat qword `IMG+0x71b6338`, quit-флаг byte `IMG+0x71b6340` (проверяется в голове цикла `0x2215ab8` и в счётных ветках; установка в 1 → выход в cleanup `0x2215dce`), колбэк фатальной записи `IMG+0x71b6348`; trap `mov dword [0],0` в `0x2215c35` и `0x2215da9` после вызова колбэка. Раскладка кластера совпадает с референсным билдом larp (heartbeat+8=quit). Отключение watchdog — не фикс: причина stall (несигнализированное ограждение) остаётся открытой.
- Heap ABI (MEASURED пробой `tools/scratch/q1_probes.rs`): `ID3D12DescriptorHeap::GetCPUDescriptorHandleForHeapStart` (слот 9) на D3D12Core пишет handle через скрытый out-параметр в RDX (`mov rax,[rcx+0xe0]; mov [rdx],rax; mov rax,rdx; ret`), НЕ возвращает в RAX; `GetDesc` (слот 8) пишет 16 байт по тому же out. Вызов как `fn(this)->usize` крашит драйвер. Офлайн: null-SRV с глубинными форматами {40,45,55,118,119,120,121} TEXTURE2D мгновенно снимает устройство, не-глубинные — нет (в игре скип null-SRV стену не сдвинул: есть второй remover в той же фазе).

## 7. Флаги и repro

- Repro-стек и текущая стена — в `docs/STATUS.md` (источник правды). Реестр флагов с классами (PROD / AB / DIAG-cold / DIAG-hot / INFRA) — `docs/FLAGS.md`, его проверяет `tools/flag_lint.py`.
- Класс важен: DIAG-cold (срабатывает на fault/init) допустим в боевом стеке, DIAG-hot (лог или ловушка на каждый вызов) — никогда: он двигает тайминг и стены.
- `RTC_XMEM_SCATTER_LOCK=1` — инструмент A/B, не лечение (P-0049: 10/10 с и без флага, причинность не доказана).
- Раннер пишет `mode.txt` отдельно от `launcher.out.txt` (иначе `Start-Process` затирает MODE), а exit-code берёт из строки `TARGET exit_code=` лаунчера: в PowerShell 5.1 `Process.ExitCode` после `Start-Process -PassThru` пустой.
- `docs/evidence/**/verify.log` — UTF-16 (Tee-Object в PS 5.1): обычный `grep` его не видит, читать через `Get-Content`/`iconv -f UTF-16LE`. Новые логи писать через `Out-File -Encoding utf8`.

## 8. Отчёт владельцу

- Формат отчёта и правила общения — AGENTS.md §0/§8. Гейт E1k — STATUS.md.
- Не обещать кадр: впереди PSO/GFX10-транслятор (многосессионная подсистема), RPF9 зашифрован. Слот `0x56` теперь назван (`CreatePipelineState`), но контейнер PSO не реализован: P-0061 опроверг presumed-причинность `IMG+0x5707b8c`, поэтому P-0062 не выполнялся.

## 9. C++ контракты (R-трек)

- Сборка: MSVC 14.44+ / CMake 3.28+ / Ninja; дерево `build/` ВНУТРИ репозитория (AGENTS §1: запись вне корня — только с разрешения). `tools/vcvars.ps1` импортирует окружение в текущий процесс. Ловушка (MEASURED R0): VS-генератор с MASM в подкаталоге кладёт obj в `loader.dir\Release\loader\...` и падает A1000 — поэтому гейт использует Ninja. `/arch:AVX2` — опция `BRIDGE_ENABLE_AVX2` (ON локально у владельца, OFF в CI: ранер не гарантирует AVX2); глобальным флагом её не делать.
- Трамплин (MEASURED `tests/test_tramp.cpp`): `push rax,rcx,rdx,r8,r9` -> `sub rsp,96` -> `xmm0..3` в `[rsp+32..95]` -> `call on_call(slot,&saved[0])` -> восстановление -> `jmp [RTC_ORIG+8*slot]`. `saved[]` по возрастанию адресов: `r9,r8,rdx,rcx,rax`; args 0..3 = `saved[3,2,1,0]`. Выравнивание: вход `rsp%16=8`, 5 push (40) -> 0, `sub 96` -> 0, `call` -> callee 8. Порядок не менять: это байтовый порт `tramp.rs`.
- `on_call` не тянет слой: инициализация — через `on_call_extra` (R1 заменит на `ensure_initialized`); тест подменяет его XMM-клоббером — так проверяется сохранение xmm0..3.
- Zero-alloc гейт: guarded global `operator new` (`core/alloc_guard.cpp`) + `core::NoAllocScope`; счётчик per-thread, `allocs_under_guard()`; тест обязан падать на любой аллокации под guard. `std::vector`/`std::string` ловятся без правки call-site.
- ABI-входы: `extern "C"` + `noexcept`; исключение не пересекает границу. D3D12Core бросает C++ exception — не звать Direct3D из proxy формой аргументов, не возвращавшей HRESULT.
- R1-фундамент (MEASURED `docs/evidence/r1/`): `core/config.cpp` — TOML-подмножество для лаунчера, `core/log.cpp` — SPSC-лог с потоком-сливом и `shutdown()`. Оба покрыты unit-тестами; C++-тестов = 201 (MEASURED: запуск `bridge_tests.exe` 2026-12-09 — «201 tests, 0 failures»). `vcvars.ps1` больше не зовёт `vcvars64.bat`: тот дёргает `reg.exe`, который может быть заблокирован, и оставляет кривой `INCLUDE` (`stddef.h` not found). Пути MSVC/SDK выводятся из `vswhere` + каталогов; `rc.exe` лежит в `Bin\<ver>\x64`, не в `Bin\x64`.
- Clean-room: GPL-референс даёт только факты/контракты; выражение — своё; provenance — `docs/PROVENANCE.md`.

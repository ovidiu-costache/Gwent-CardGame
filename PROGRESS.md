# Progres Tema 1

## Etapa 1 — Scenă 2D independentă

- Implementată pe ramura `feature/tema1`. Scena desenează un dreptunghi turcoaz într-un spațiu logic de 16 × 9.
- Create `src/lab_m1/tema1/tema1.h`, `src/lab_m1/tema1/tema1.cpp`, `AGENTS.md` și acest fișier. Modificate `src/lab_m1/lab_list.h` și `src/main.cpp` pentru pornirea scenei.
- CMake a regenerat soluția existentă, iar buildul Debug x64 a reușit. Studentul a verificat manual afișarea dreptunghiului și păstrarea proporțiilor la redimensionare.
- După revizuirea comentariilor, buildul Debug x64 a reușit din nou. Codul de randare este identic în afara comentariilor.

## Etapa 2 — Tabla și reprezentarea cărților

- Implementată pe ramura `feature/tema1` în `tema1.h` și `tema1.cpp`. Tabla statică are două jumătăți, fiecare cu o zonă de mână, o zonă de plasare, un pachet și un indicator de viață. Datele de probă folosesc 10 puncte de viață pentru jucător și 8 din 10 pentru adversar.
- Mâna jucătorului conține cele șase tipuri Gwent, cu simboluri distincte și câte un marcaj lateral pentru fiecare unitate de valoare. Fundalul simbolului este pătrat la cărțile permanente și romb la cele temporare. Mâna adversarului are patru cărți cu spate identic.
- Buildul complet Debug x64 a reușit fără erori de compilare sau linkare. Prima încercare a compilat și a linkat, dar sandboxul a blocat recrearea joncțiunilor din directorul executabilului. Buildul rulat cu permisiunile necesare a finalizat și pasul post-build.
- Scena a fost verificată vizual în fereastra inițială și maximizată. În ambele cazuri, tabla a rămas centrată și proporțională, iar zonele, cele șase fețe, spatele advers identic, cele două pachete și indicatorii de viață au rămas vizibili. Executabilul s-a închis cu codul 0.

## Etapa 3 — Aranjarea și repoziționarea cărților

- Ambele mâini și ambele zone de plasare folosesc aceeași aranjare pe un rând centrat. Ordinea vine din vector, iar distanța dintre centre scade când rândul se umple. Cu dimensiunile actuale încap până la 11 cărți fără suprapunere la destinație. Peste acest prag, fiecare carte rămâne parțial vizibilă.
- Fiecare carte are o poziție curentă și o țintă în coordonate logice. La transfer se recalculează țintele în ambele rânduri. În fiecare cadru, `glm::mix` apropie poziția curentă de țintă cu factorul `std::min(1.0f, 8.0f * deltaTimeSeconds)`. Sub pragul de 0,005 unități, cartea se fixează pe țintă.
- Comenzi temporare în `OnKeyPress`, pe rândul numeric de sus. **1** mută ultima carte din mâna jucătorului pe tablă, **2** mută ultima carte de pe tabla jucătorului în mână, **3** mută ultima carte din mâna adversarului pe tablă, iar **4** mută ultima carte de pe tabla adversarului în mână. Cărțile adversarului sunt vizibile cu fața pe tablă pentru verificarea ordinii.
- Buildul Debug x64 a compilat și linkat. Prima rulare a fost blocată la recrearea joncțiunilor de resurse. Buildul complet, inclusiv pasul post-build, a reușit cu permisiunile necesare.
- Înainte de simplificare, mutările și proporțiile la maximizare au fost verificate în fereastra OpenGL, iar studentul a confirmat manual comenzile 1–4.
- După simplificare, buildul complet Debug x64 a reușit. Un test temporar cu scena OpenGL a trimis tastele 1–4 prin callbackul frameworkului, cu apăsarea și eliberarea procesate separat. A verificat pozițiile intermediare și finale, centrarea celor patru rânduri, păstrarea ordinii și comenzile pe rânduri goale, în două cicluri complete. În executabilul obișnuit am verificat vizual maximizarea și revenirea la dimensiunea inițială. Apăsările simulate prea scurte pot fi omise când apăsarea și eliberarea ajung în același cadru. Rândurile cu peste 11 cărți rămân neverificate vizual.

## Etapa 4 — Împărțirea inițială

- Ambele mâini pornesc goale. La fiecare aproximativ 0,30 s se adaugă câte o carte din fiecare pachet prestabilit, până la zece cărți de fiecare parte. Mutările de probă nu declanșează extrageri noi.
- Cartea nouă este desenată la pachet în primul cadru. `ArrangeCards()` recalculează țintele din mână în ordinea vectorului, iar `UpdateCardPositions()` apropie toate cărțile de țintele lor în cadrele următoare. Mâna de jos se vede cu fața, iar cea de sus cu spatele.
- Tastele temporare **1–4** se activează după ce toate cărțile împărțite ajung la ținte. **R** poate fi apăsat oricând și reia împărțirea cu mâinile și zonele de plasare goale. Factorul pentru `glm::mix` este limitat la 0,5, iar fixarea pe țintă sub pragul de 0,005 rămâne activă.
- Buildul Debug x64 a compilat și linkat. Sandboxul a blocat recrearea joncțiunilor de resurse, iar buildul a trecut complet cu permisiunile necesare.
- În executabilul obișnuit am verificat vizual câte zece cărți separate pe rând, fețele jucătorului, spatele identic al adversarului și centrarea la maximizare și la revenire. Un test temporar în context OpenGL a verificat două distribuiri complete, pozițiile exacte la fiecare pachet, deplasarea și rearanjarea în cadrele următoare, ordinea, sosirea la ținte, redimensionarea în timpul împărțirii și tastele **1–4** și **R** prin callbackul GLFW. După mutarea unei cărți pe tablă, mâna a rămas la nouă cărți până la întoarcerea ei.

- După aceste corecții, buildul complet Debug x64 a trecut. Am repetat două distribuiri într-un context OpenGL, cu verificări de pixeli la pachete, în mișcare și după redimensionare. Testul a confirmat 10 cărți per jucător, blocarea comenzilor până la sosirea ultimei perechi, reluarea cu **R** în timpul și după împărțire, precum și deplasarea la jumătatea distanței într-un cadru simulat de 0,50 s.

## Etapa 5 — Drag & Drop

- După ce toate cele zece cărți din fiecare mână ajung la ținte, clicul stâng caută doar în mâna proprie, în ordinea inversă desenării. Testul folosește dreptunghiul de la poziția afișată a fiecărei cărți. În timpul tragerii, cartea păstrează punctul de prindere, este exceptată de la repoziționarea automată și se desenează ultima.
- Cursorul se convertește din coordonatele ferestrei în pixeli de framebuffer, cu axa Y orientată în sus. Se aplică inversul aceleiași scalări uniforme și centrări folosite la desenare. Dreptunghiul valid de plasare este panoul verde din jumătatea jucătorului.
- La o plasare validă, cartea trece pe tablă cu poziția curentă, iar `ArrangeCards()` recalculează țintele din ambele rânduri. Ordinea cărților rămase în mână se păstrează. La o plasare invalidă, ținta din mână este păstrată și `UpdateCardPositions()` animă revenirea. **R** anulează tragerea și reia împărțirea. Tastele de probă **1–4** au fost eliminate.
- Buildul complet Debug x64 a trecut. Prima încercare a compilat și linkat, iar pasul post-build a fost blocat la joncțiunile de resurse. Reluarea cu permisiunile necesare a refăcut joncțiunile și a încheiat buildul cu succes.
- Un test temporar în context OpenGL a trimis evenimente prin callbackurile GLFW ale frameworkului, în cadre separate. A verificat prima carte, una din mijloc și ultima, selecția după poziția curentă și alegerea cărții de deasupra la suprapunere. Citirea unui pixel a confirmat că prima carte trasă peste ultima rămâne vizibilă deasupra ei. Testul a verificat plasarea validă, respingerea în mâna proprie, în partea adversă și imediat în afara panoului, animațiile de plasare și revenire, centrarea și ordinea. Au trecut și blocarea la împărțire, clicul drept, selecția din mâna adversă și de pe tablă, tastele **1–4**, redimensionarea pe ambele axe, maximizarea, mutările repetate până la golirea mâinii și resetarea cu **R** în timpul tragerii. Testul s-a încheiat cu codul 0.
- În executabilul obișnuit am verificat vizual cele zece cărți pe fiecare rând, spatele advers și tabla maximizată. Studentul a confirmat testarea cu mouse fizic a plasărilor valide și invalide, a tragerii după redimensionarea ferestrei și a mutărilor repetate. În testul maximizat, fereastra și framebufferul au avut ambele 1920 × 991 pixeli. Un raport de scalare diferit de 1:1 între framebuffer și fereastră nu a fost testat fizic.

## Etapa 6 — Mutarea adversarului și întoarcerea cărții

- Un drop valid intră în `Waiting` dacă adversarul mai are cărți. `CardsAtTargets(playerField)` confirmă că toate cărțile de pe tabla jucătorului s-au așezat. Din cadrul următor, `UpdateOpponentTurn()` acumulează timpul cu `deltaTimeSeconds` și apelează o singură dată `PlayOpponentCard()` după o secundă. Adversarul alege un indice cu `std::rand() % dimensiunea mâinii`, folosind inițializarea deja făcută la pornire în `main.cpp`. Cartea trece pe tablă cu poziția curentă, iar ordinea celorlalte cărți din mână se păstrează. `ArrangeCards()` recalculează țintele celor două rânduri adverse, iar `UpdateCardPositions()` animă deplasarea. Un drop invalid sau o mână adversă goală nu declanșează așteptarea.
- Cartea se deplasează cu spatele vizibil. După ce ajunge exact la țintă, `UpdateOpponentTurn()` pornește o rotație de 180° în 0,60 s. `DrawOpponentCard()` aplică translația la centrul cărții și matricea de rotație în jurul axei OY din Lab 4. La jumătate trece la față, cu o oglindire locală pe X care păstrează simbolul și marcajele în orientarea obișnuită după rotație. Proiecția ortografică și centrarea din Lab3_Vis2D rămân aceleași.
- Stările `Waiting`, `Moving` și `Flipping` blochează selecția. Jocul revine în `Idle` la finalul rotației, unde se pot integra ulterior efectele. **R** resetează starea și ambele cronometre înainte de a relua împărțirea.
- Buildul Debug x64 a compilat și linkat. Prima rulare a fost blocată de sandbox la refacerea joncțiunilor de resurse; buildul complet a trecut după reluare.
- Un test temporar într-un context OpenGL a trimis evenimente prin callbackurile frameworkului și a verificat 10 ture până la golirea ambelor mâini, cu 5 indici de selecție diferiți. Au trecut verificările pentru drop invalid și revenire, o singură mutare la drop valid, păstrarea ordinii și rearanjarea animată, blocarea în ambele faze și reluarea după flip, precum și **R** în timpul deplasării, al rotației și după final. Citirea pixelilor a confirmat spatele în mișcare și la sosire, îngustarea spre muchie, fața după jumătate și marcajele orientate corect. Testul a redimensionat fereastra în ambele faze și a confirmat selecția după redimensionare. A verificat și cazul unei mâini adverse goale forțate și faptul că tastele **1–4** nu mută cărți. Testul s-a încheiat cu codul 0.
- Studentul a confirmat manual comportamentul adversarului înainte de adăugarea pauzei. După modificarea temporizării, buildul complet Debug x64 a trecut. Un test OpenGL cu callbackuri GLFW și durate controlate pe cadru a verificat că timpul rămâne zero până la așezarea cărților jucătorului inclusiv, adversarul nu pleacă la 0,75 s și mută exact o carte la 1,00 s. Testul a trecut 10 ture, blocarea selecției în toate cele trei faze, drop-ul invalid, mâna adversă goală și **R** în fiecare fază. Pixelii au confirmat spatele în mișcare, muchia la 90°, fața în a doua jumătate și afișarea normală a cărților adverse deja jucate în timpul pauzei. Testul s-a încheiat cu codul 0.
- Studentul a testat manual pauza de o secundă cu mouse-ul fizic și a confirmat că succesiunea turei adversarului se simte natural. Validarea nu a inclus scalare DPI cu raport diferit de 1:1. Efectele, modificarea vieții și stabilirea câștigătorului rămân pentru etapele următoare.

## Cerințe de bază (150p)

- [x] **Etapa 2 · Tabla (20p)** — Două jumătăți, două pachete, mâna proprie jos cu fețele vizibile și mâna adversă sus cu spatele identic. Cărți colorate după tip, simbol geometric care indică și categoria, valoarea V reprezentată geometric în lateral.
- [x] **Etapa 3 · Aranjarea (20p)** — Ambele mâini și ambele zone de plasare au rânduri centrate, cu spațiere egală și ordinea păstrată. La transfer, cărțile trec animat de la poziția curentă la cea nouă.
- [x] **Etapa 4 · Împărțirea (15p)** — Ambele pachete distribuie la început câte zece cărți. Fiecare carte pornește din pachet și se deplasează până în mână. După secvența inițială nu se mai extrag cărți.
- [x] **Etapa 5 · Drag & drop (35p)** — Test dreptunghiular la clic stâng pe o carte din mână și la eliberare. Cartea urmărește cursorul la mișcarea mouse-ului și se desenează deasupra scenei. Drop-ul în jumătatea proprie o plasează și declanșează aranjarea. Drop-ul invalid o readuce animat la poziția inițială.
- [x] **Etapa 6 · Adversarul (5p)** — După plasarea validă, alege aleator o carte din mână și o plasează pe jumătatea proprie, întâi cu spatele vizibil. Tura adversarului se încheie la finalul rotației.
- [ ] **Etapele 7–8 · Efecte și UI (50p)** — Damage scade viața adversă, Heal reface viața proprie până la maxim, Shield absoarbe damage. Viața inițială și cea rămasă se afișează cu câte un dreptunghi per unitate, cu scutul separat. Dintre temporare, planul propune Scorch, Clear Weather și Frost Weather. După ambele plasări se rezolvă și cărțile încă active din turele trecute. Temporarele pierd o unitate de V după aplicare, iar orice carte cu V ajuns la zero se elimină.
- [ ] **Etapa 9 · Finalul (5p)** — Jocul se oprește la viață zero, cu remiză dacă ambele vieți ajung simultan la zero. Când ambele mâini sunt goale, câștigă viața mai mare. Propunem remiză dacă viețile sunt egale.

Ordinea oficială este **Scorch → Spion → Clear Weather → Frost Weather → War Horn → Shield → Damage → Heal**. În jocul de bază se parcurg fazele tipurilor alese, păstrându-le ordinea.

## Avansate (75p) și bonusuri

- [ ] **Lane-uri (25p)** — Melee, ranged și siege în fiecare jumătate, cu evidențiere la drag, validarea plasării și vreme specifică. Frost pentru melee, Ceață pentru ranged, Rain pentru siege.
- [ ] **Cărți suplimentare (20p)** — Momeală și Medic, plus cele două temporare rămase, Spion și War Horn.
- [ ] **Lideri (15p) și selecție (5p)** — Meniu cu forme distincte, evidențiere prin contur mărit și al doilea clic pentru pornire. Liderul advers este aleator. Abilitatea se activează prin clic o dată pe meci, apoi liderul devine gri.
- [ ] **Runde (10p)** — Două victorii din cel mult trei runde, cu două cristale per jucător. Viața se resetează, tabla se golește, mâinile se păstrează. Zece cărți la început și câte una nouă în rundele 2 și 3.

Exemplele de bonus Gwent sunt construirea pachetului într-un meniu și alegerea inteligentă a mutării adverse. Rămân în afara planului de bază.

## Riscuri de clarificat înainte de implementare

- Stabilim când expiră scutul neconsumat, cum se rezolvă două efecte de același tip, ce se întâmplă cu Frost anulat de Clear și dacă o temporară anulată de Scorch pierde V. Scorch țintește cartea adversă jucată în tura curentă dacă valoarea ei este cel puțin V. Frost reduce cu o unitate valoarea cărților de pe tabla adversă, iar Clear anulează vremea activă pentru ambele părți.
- Rezolvăm damage-ul ambelor părți înainte de a decide un zero simultan. Clarificăm dacă viața zero oprește tura înainte de Heal. Testăm și ultima tură, cu ambele mâini goale după plasări.
- Folosim infrastructura de randare a frameworkului și implementăm cerințele proprii, inclusiv transformările și proiecția. `RenderMesh2D` din framework preia matricile camerei standard, pe care regulamentul o restricționează. Pentru predare, arhiva trebuie să conțină resursele necesare, cu soluția curățată de executabile.

[Cerința completă și baremul](https://ocw.cs.pub.ro/courses/egc/teme/2026/01) · [Regulamentul general](https://ocw.cs.pub.ro/courses/egc/teme/regulament)

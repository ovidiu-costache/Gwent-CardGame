# Reguli de lucru pentru Tema 1

Regulile se aplică tuturor etapelor temei.

## Stil și consecvență

- Înainte de editare, citește codul existent al temei. Păstrează denumirile și organizarea lui. Preferințele de mai jos au prioritate față de formatarea din etapele anterioare ale temei.
- Folosește acolade pentru fiecare `if`, `else`, `for` și `while`, chiar și pentru o singură instrucțiune. Deschide blocul de control pe aceeași linie și scrie `} else {` pe o singură linie. La funcții, pune acolada de deschidere pe linia următoare.
- Păstrează condițiile și expresiile pe o singură linie cât timp se citesc ușor într-un editor lat. Împarte o linie când ajută la citire, fără o limită automată de 80 de caractere.
- Separă pașii logici diferiți dintr-o funcție printr-o singură linie goală. Grupează instrucțiunile înrudite. Evită blocurile lungi neîntrerupte și liniile goale inutile după fiecare instrucțiune.
- Folosește `i++` pentru contoare întregi și forma postfixată echivalentă pentru decrementare. Schimbă forma doar când valoarea expresiei este ignorată.
- Scrie ramuri `if` și `else` în locul operatorului ternar. În `switch`, pune fiecare etichetă `case`, fiecare atribuire și fiecare `break;` pe linii separate. Evită alinierea artificială a atribuirilor cu spații.
- Folosește variabile locale obișnuite fără `const` când calificatorul nu ajută la înțelegerea codului. Păstrează referințele `const` din parametri și la cărțile citite, constantele pentru dimensiuni, reguli și paletă, precum și calificatorii care protejează o valoare fixă importantă.
- Alege componentele RGB scrise manual în pași de `0.05f`, între `0.00f` și `1.00f`. Păstrează contrastul și identitatea culorilor. Lasă neschimbate valorile de joc, geometria, transformările, timpii de animație și factorii folosiți pentru culorile derivate.
- Păstrează compatibilitatea cu C++11.
- Scrie C++ simplu, cu nume clare, pe care un student de anul al treilea îl poate înțelege și explica. Evită clasele ajutătoare inutile, tiparele avansate, frameworkurile generice, calculele complicate, abstractizările greu de urmărit și bibliotecile suplimentare.
- Scrie comentarii scurte și naturale în română, fără diacritice și fără punct la final. Comentează doar ce are nevoie de context. Păstrează comentariile originale ale frameworkului când rămân corecte.
- Construiește și compune explicit matricile 2D de translație, rotație și scalare. Evită `components/transform.h` pentru aceste transformări.
- Implementează o singură funcționalitate per etapă și păstrează comportamentul deja verificat. Refactorizează codul funcțional din afara etapei doar dacă există un motiv concret.

## Verificări obligatorii

Înainte de implementare:

1. Consultă secțiunile relevante din [cerințele oficiale și barem](docs/EGC_TEMA1_REQUIREMENTS.md) înainte de implementarea sau revizuirea unei etape.
2. Consultă materialele laboratoarelor EGC relevante și implementările locale ale acestora.
3. Identifică tehnicile predate care pot rezolva cerința. Preferă conceptele din laboratoarele EGC 1–5.
4. Alege cea mai simplă soluție rezonabilă, în stilul descris mai sus.

După implementare:

1. Compară rezultatul cu cerințele exacte ale temei.
2. Verifică dacă soluția folosește tehnici de laborator ușor de înțeles.
3. Verifică dacă modificările respectă preferințele de stil de mai sus.
4. Rulează buildul Debug x64, testează funcționalitatea afectată și consemnează rezultatele reale în `PROGRESS.md`.
5. Precizează ce cerințe sunt implementate parțial sau rămân de implementat.

Prioritizează funcționarea corectă în jocul obișnuit, scenariile manuale relevante și testele automate țintite. Rulează teste de stres extinse doar când există un motiv concret.

Dacă ai nevoie de o tehnică neacoperită la laborator, explică de ce este necesară și preferă o variantă mai simplă când există.

## Explicația fiecărei etape

În răspunsul final:

- Numește funcțiile noi importante și explică rolul lor.
- Explică în română simplă algoritmul sau formula principală și legătura cu funcționalitatea existentă.
- Precizează ce concepte de laborator ai folosit și dă pașii exacți de testare.
- Menționează limitele și cerințele rămase. Păstrează explicația concisă, cu suficiente detalii pentru prezentarea orală.

## Git

- Ramura activă este stabilită de etapa aprobată. Pentru etapele avansate curente de lane-uri, lucrează pe `feature/gwent-lanes`. Păstrează stabilă ramura `feature/tema1`, lasă `main` intactă și evită merge-urile.
- Păstrează fișierele frameworkului și implementările laboratoarelor.
- Cere aprobare explicită pentru fiecare commit și pentru fiecare push. Finalizarea unei etape nu reprezintă aprobare pentru niciuna dintre acțiuni.

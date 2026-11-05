# Reguli de lucru pentru Tema 1

Regulile se aplică tuturor etapelor temei.

## Stil și consecvență

- Înainte de editare, citește codul existent al temei. Urmează formatarea, denumirile, organizarea și stilul lui în tot proiectul.
- Scrie C++ simplu, cu nume clare, pe care un student de anul al treilea îl poate înțelege și explica. Evită clasele ajutătoare inutile, tiparele avansate, frameworkurile generice, calculele complicate, abstractizările greu de urmărit și bibliotecile suplimentare.
- Scrie comentarii scurte și naturale în română, fără diacritice și fără punct la final. Comentează doar ce are nevoie de context. Păstrează comentariile originale ale frameworkului când rămân corecte.
- Construiește și compune explicit matricile 2D de translație, rotație și scalare. Evită `components/transform.h` pentru aceste transformări.
- Implementează o singură funcționalitate per etapă și păstrează comportamentul deja verificat. Refactorizează codul funcțional din afara etapei doar dacă există un motiv concret.

## Verificări obligatorii

Înainte de implementare:

1. Citește secțiunile relevante din cerința oficială și din barem.
2. Consultă materialele laboratoarelor EGC relevante și implementările locale ale acestora.
3. Identifică tehnicile predate care pot rezolva cerința. Preferă conceptele din laboratoarele EGC 1–5.
4. Alege cea mai simplă soluție rezonabilă, în stilul codului existent.

După implementare:

1. Compară rezultatul cu cerințele exacte ale temei.
2. Verifică dacă soluția folosește tehnici de laborator ușor de înțeles.
3. Verifică dacă modificările respectă stilul codului existent.
4. Rulează buildul Debug x64, testează funcționalitatea afectată și consemnează rezultatele reale în `PROGRESS.md`.
5. Precizează ce cerințe sunt implementate parțial sau rămân de implementat.

Dacă ai nevoie de o tehnică neacoperită la laborator, explică de ce este necesară și preferă o variantă mai simplă când există.

## Explicația fiecărei etape

În răspunsul final:

- Numește funcțiile noi importante și explică rolul lor.
- Explică în română simplă algoritmul sau formula principală și legătura cu funcționalitatea existentă.
- Precizează ce concepte de laborator ai folosit și dă pașii exacți de testare.
- Menționează limitele și cerințele rămase. Păstrează explicația concisă, cu suficiente detalii pentru prezentarea orală.

## Git

- Lucrează pe ramura `feature/tema1`. Lasă `main` intactă și evită merge-urile.
- Păstrează fișierele frameworkului și implementările laboratoarelor.
- Cere aprobare explicită pentru fiecare commit și pentru fiecare push. Finalizarea unei etape nu reprezintă aprobare pentru niciuna dintre acțiuni.

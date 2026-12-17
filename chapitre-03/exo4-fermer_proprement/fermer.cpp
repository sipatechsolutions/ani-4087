#include "NKWindow/NKMain.h"
#include "NKWindow/Core/NkWindow.h"
#include "NKEvent/NkWindowEvent.h"
#include "NKEvent/NkKeyboardEvent.h"
#include "NKTime/NkClock.h"
#include <cstdio>
using namespace nkentseu;

int nkmain(const NkEntryState &) {
	NkWindowConfig cfg;
	cfg.title = "La salle";
	NkWindow window(cfg);
	if (!window.IsValid()) return 1;

	bool running = true;			  // LE seul interrupteur de la boucle
	const char *raison = "?";
	NkEventSystem &events = NkEvents();
	events.AddEventCallback<NkWindowCloseEvent>([&](NkWindowCloseEvent *) {
		running = false;
		raison = "croix";
	});
	events.AddEventCallback<NkKeyPressEvent>([&](NkKeyPressEvent *e) {
		if (e->GetKey() == NkKey::NK_ESCAPE) {
			running = false;
			raison = "echap";
		}
	});

	long images = 0;
	while (running) {
		events.PollEvents();
		++images;
		NkClock::Sleep((int64)10);
	}

	// L'endroit unique ou l'on arrive, quelle que soit la sortie.
	window.Close();
	if (FILE *f = std::fopen("sortie_fermer.txt", "a")) {
		std::fprintf(f, "sortie par %s apres %ld images\n", raison, images);
		std::fclose(f);
	}
	return 0;
}

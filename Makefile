CC = gcc
CFLAGS = -Wall -fPIC
LDFLAGS = -ldl
GTK_FLAGS = `pkg-config --cflags --libs gtk+-3.0`

# On a remplacé "politiques" par "politiques_so" ici :
all: simulateur gui politiques_so

simulateur: src/simulateur.c
	$(CC) -Wall -o simulateur src/simulateur.c $(LDFLAGS)

gui: src/gui.c
	$(CC) -Wall -o simulateur_gui src/gui.c $(GTK_FLAGS)

# On a remplacé "politiques" par "politiques_so" ici :
politiques_so: politiques/fifo.c politiques/sjf.c politiques/rr.c politiques/priorite.c
	$(CC) $(CFLAGS) -shared -o politiques/fifo.so politiques/fifo.c
	$(CC) $(CFLAGS) -shared -o politiques/sjf.so politiques/sjf.c
	$(CC) $(CFLAGS) -shared -o politiques/rr.so politiques/rr.c
	$(CC) $(CFLAGS) -shared -o politiques/priorite.so politiques/priorite.c

clean:
	rm -f simulateur simulateur_gui politiques/*.so

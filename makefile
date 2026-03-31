NOMES = imglib convolucao
NOME_PROG = main

all: $(NOME_PROG)
	rm *.o 

%.o: %.c %.h
	gcc $< -c -o $@

$(NOME_PROG): $(NOME_PROG).c $(addsuffix .o, $(NOMES))
	gcc $^ -lm -o $@

clean: 
	rm $(NOME_PROG)
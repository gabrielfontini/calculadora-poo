# --- Variáveis de Compilação ---

# O compilador C++
CXX = g++

# O nome do seu programa executável final (Ajustado)
TARGET = calculadora.exe

# Flags do compilador:
# -std=c++17: Padrão C++17
# -Wall: Ativa avisos
# -g: Debug
# -Icore: (IMPORTANTE) Diz ao compilador para procurar headers na pasta 'core'
CPPFLAGS = -std=c++17 -Wall -g -Icore

# Flags do linker
LDFLAGS =

# --- Descoberta Automática de Arquivos ---

# Encontra todos os .cpp na pasta atual E na pasta core
# Adicionamos $(wildcard core/*.cpp) aqui
SRCS = $(wildcard *.cpp) $(wildcard core/*.cpp)

# Gera a lista de objetos (.o) mantendo a estrutura de pastas
# Ex: "main.cpp" vira "main.o", "core/console.cpp" vira "core/console.o"
OBJS = $(SRCS:.cpp=.o)

# --- Regras do Make ---

.PHONY: all clean run

# Regra padrão
all: $(TARGET)

# Regra de Vinculação (Linking)
$(TARGET): $(OBJS)
	@echo "Linkando o executável..."
	$(CXX) $(LDFLAGS) -o $@ $^
	@echo "Sucesso! Executável criado: $(TARGET)"

# Regra de Compilação (Pattern Rule)
# Compila tanto os arquivos da raiz quanto os da pasta core
%.o: %.cpp
	@echo "Compilando $<..."
	$(CXX) $(CPPFLAGS) -c -o $@ $<

# Regra de Limpeza
clean:
	@echo "Limpando arquivos gerados..."
	rm -f $(OBJS) $(TARGET)

# Regra para executar
run: all
	@echo "Executando $(TARGET)..."
	./$(TARGET)
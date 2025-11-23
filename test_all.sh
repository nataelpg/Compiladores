#!/bin/bash

# Verifica se um argumento foi passado
if [ -z "$1" ]; then
  echo "Uso: $0 <pasta>"
  exit 1
fi

PASTA="$1"
LOG_DIR="logs/validos"

# Cria a pasta de logs se não existir
mkdir -p "$LOG_DIR"

# Verifica se a pasta de entrada existe
if [ ! -d "$PASTA" ]; then
  echo "Erro: '$PASTA' não é uma pasta válida."
  exit 1
fi

# Contador para nomes iterativos de logs
i=1

# Executa o compilador para cada arquivo dentro da pasta
for arquivo in "$PASTA"/*; do
  if [ -f "$arquivo" ]; then
    base=$(basename "$arquivo")                 
    log_file="$LOG_DIR/log_${i}_${base%.pas}.txt"

    echo "🔹 Executando $arquivo..."
    ./compilador "$arquivo" ; opt -passes=verify -opaque-pointers output.ll -o /dev/null > "$log_file"
    echo "📝 Saída salva em $log_file"
    echo "--------------------------------------"

    ((i++))
  fi
done

# Mensagem final
echo
echo "✅ Execução concluída! Logs disponíveis em '$LOG_DIR/'"

#!/bin/bash

# Verifica se um argumento foi passado
if [ -z "$1" ]; then
  echo "Uso: $0 <pasta>"
  exit 1
fi

PASTA="$1"

# Verifica se a pasta existe
if [ ! -d "$PASTA" ]; then
  echo "Erro: '$PASTA' não é uma pasta válida."
  exit 1
fi

# Executa o compilador para cada arquivo dentro da pasta
for arquivo in "$PASTA"/*; do
  if [ -f "$arquivo" ]; then
    echo "🔹 Executando $arquivo..."
    ./compilador "$arquivo"
    echo "--------------------------------------"
  fi
done

# Mantém o terminal aberto
echo
echo "✅ Execução concluída!"
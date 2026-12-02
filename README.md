# Jogo da Forca

Jogo de terminal para duas pessoas. Uma escolhe o tema e a palavra; a outra tenta adivinhar. Quem vence soma pontos conforme a dificuldade: facil 1, normal 3 e dificil 7. Os papeis se alternam a cada rodada.

## Compilar e executar

Com GCC ou Clang e suporte a C99, na pasta do projeto:

```sh
gcc -std=c99 -Wall -Wextra -pedantic forca.c jogo.c terminal.c placar.c historico.c -o forca
./forca
```

No PowerShell, execute `.\forca.exe`. O compilador precisa estar no PATH. Para compilar pelo VS Code no Windows, use a tarefa de compilacao incluida.

## Como jogar

- Informe os nomes (ate 9 caracteres), escolha quem adivinha primeiro e selecione a dificuldade em cada rodada: facil (6 erros), normal (4 erros) ou dificil (3 erros). Depois informe um tema (ate 29 caracteres).
- A pessoa desafiante informa uma palavra ou frase de ate 60 caracteres, incluindo espacos. Acentos portugueses e cedilha sao aceitos; maiusculas e minusculas sao equivalentes. Para adivinhar, digite a letra sem acento: `a` revela tambem `á`, `â` e `ã`, por exemplo. Os espacos aparecem desde o inicio. Em Linux e macOS use um terminal UTF-8; no Windows o programa configura o console para UTF-8.
- Ao digitar a palavra em um terminal, a entrada fica oculta, sem asteriscos. Em entradas redirecionadas, como testes por arquivo, a leitura funciona normalmente. Ao fim da rodada, a palavra e exibida no resultado.
- Letras ja tentadas aparecem na tela. Repeticoes e entradas invalidas nao gastam tentativas. Os pontos de cada rodada sao salvos em `placar-forca.txt` na pasta em que o programa foi iniciado e carregados pelo nome na proxima partida. Use nomes diferentes e exatamente iguais aos das partidas anteriores. A pasta precisa permitir gravacao; se nao permitir, o jogo avisa.
- No menu inicial, consulte o ranking e o historico. As novas partidas registram data e hora locais, jogadores, modo, dificuldade, resultado e pontos. Partidas anteriores nao tinham esses detalhes; seus pontos continuam no placar. No terminal, os registros do placar tambem aparecem separados do historico detalhado e incluem partidas antigas e novas. Cada registro antigo vale 1 ponto, pois a dificuldade anterior nao foi salva. Versoes anteriores do jogo nao leem o novo formato de pontos corretamente.

## Testar as regras

```sh
gcc -std=c99 -Wall -Wextra -pedantic jogo.c teste_jogo.c -o teste_jogo
./teste_jogo
```

No Windows, execute `.\teste_jogo.exe`. O teste termina sem mensagem quando passa.

`jogo.c` contem as regras; `terminal.c`, a entrada e exibicao; `placar.c`, o historico de pontos; e `forca.c`, o fluxo das rodadas.

## Interface grafica (Windows)

A versao grafica usa [raylib 6.2](https://github.com/raysan5/raylib/releases/tag/6.2), com o pacote `win64_mingw-w64` e um compilador MinGW-w64 de 64 bits. Extraia o pacote e ajuste o caminho em `$ray` para a pasta extraida. No PowerShell, na pasta do projeto:

```powershell
$ray = 'C:\caminho\para\raylib-6.2_win64_mingw-w64'
gcc -std=c99 -Wall -Wextra -pedantic -I "$ray\include" grafico.c jogo.c placar.c perfis.c palavras.c historico.c -L "$ray\lib" -lraylib -lopengl32 -lgdi32 -lwinmm -mwindows -o forca-grafica.exe
.\forca-grafica.exe
```

No menu Perfis, cadastre cada jogador uma vez. Na preparacao, selecione dois perfis diferentes; tambem e possivel cadastrar um perfil a partir da tela de selecao. Os nomes aceitam ate 9 bytes em UTF-8 (letras acentuadas ocupam mais de um byte), nao podem comecar ou terminar com espaco e nao podem ser duplicados, mesmo com diferenca entre letras maiusculas e minusculas ASCII. Os perfis ficam em `perfis-forca.txt` na pasta de execucao; a pasta precisa permitir gravacao. Eles nao exigem senha e nao impedem outra pessoa de seleciona-los. A interface usa uma fonte instalada no sistema (Segoe UI no Windows), com retorno a fonte padrao da raylib se ela nao estiver disponivel.

Para gerenciar, abra **Perfis** e clique no perfil. O nome exibido pode ser alterado preservando os pontos; nomes ja usados por outro perfil ou pelo historico sao recusados. O jogo guarda essa alteracao em `apelidos-forca.txt` e conserva o nome original como identificador no placar, que aparece na tela de gerenciamento. A versao de terminal continua utilizando o nome original. Para excluir um perfil, confirme na tela; o historico e preservado. Se o perfil for cadastrado novamente com o nome original, seu nome exibido e seus pontos anteriores voltam a aparecer. Mantenha os arquivos de perfis, apelidos e placar juntos para conservar esses dados.

Se ja tiver um placar, cadastre o nome exatamente como foi usado antes (inclusive maiusculas e acentos) para manter os pontos correspondentes. Os arquivos antigos nao sao apagados nem importados automaticamente. Ao jogar, selecione os dois perfis, clique no jogador que vai adivinhar e escolha a dificuldade. Na tela seguinte, o outro jogador informa o tema e a palavra. Clique nos campos e use Tab para alternar entre tema e palavra. A palavra secreta fica oculta; na rodada use o teclado ou clique nas letras. O ranking mostra os dez jogadores com mais pontos e usa o mesmo arquivo `placar-forca.txt` da versao de terminal, na pasta de execucao. A versao de terminal continua disponivel com o comando anterior e continua usando nomes digitados.

Ao escolher **Jogar sozinho**, selecione um perfil, categoria e dificuldade. As categorias sao animais, alimentos e estados brasileiros (incluindo o Distrito Federal). O computador sorteia uma palavra entre as opcoes da categoria. Partidas solo nao alteram o placar, mesmo em caso de vitoria. Os registros anteriores permanecem no arquivo de placar, que nao identifica o modo de jogo. A lista fica em `palavras.c`; o modo solo esta disponivel na interface grafica.

O historico detalhado fica em `historico-forca.txt` na pasta de execucao e e acessivel pelo menu principal. Ele inclui partidas solo e em dupla concluidas a partir desta versao; palavras secretas nao sao gravadas. O placar e o historico sao arquivos separados: se um nao puder ser salvo, o jogo exibe um aviso. Mantenha o historico junto dos arquivos de perfis, apelidos e placar.

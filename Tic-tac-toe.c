
board = [" " for _ in range(9)]

def display():
    print()
    for i in range(0, 9, 3):
        print("|".join(board[i:i+3]))
        if i < 6:
            print("-----")

def check_winner():
    wins = [
        (0,1,2), (3,4,5), (6,7,8),
        (0,3,6), (1,4,7), (2,5,8),
        (0,4,8), (2,4,6)
    ]

    for a, b, c in wins:
        if board[a] == board[b] == board[c] != " ":
            return board[a]

    return None

player = "X"

for turn in range(9):
    display()

    pos = int(input(f"Player {player}, enter position (1-9): ")) - 1

    if pos < 0 or pos >= 9 or board[pos] != " ":
        print("Invalid position! Try again.")
        continue

    board[pos] = player

    if check_winner():
        display()
        print("Winner:", player)
        break

    player = "O" if player == "X" else "X"

else:
    display()
    print("It's a Draw!")

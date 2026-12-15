#include "pyramid.h"

PyramidXO::PyramidXO() : bgf::Board<char>(3, 5, BLANK) {}

bool PyramidXO::update_board(const bgf::Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();
	char s = move.get_symbol();

	if (!in_bounds(x, y) || board[x][y] != BLANK || abs(y-2)>x) {
		return false;
	}
	board[x][y] = s;
	n_moves++;
	return true;
}

bool PyramidXO::is_win(const bgf::Player<char>& player) const {    
	char s = player.get_symbol();
	const int dirs[4][2] = {{0,1}, {1,0}, {1,1}, {1,-1}};
	for (int i=0; i<rows; i++) {
		for (int j=0; j<columns; j++) {
			for (const auto& dir : dirs) {
				int k=0;
				while (k<3) {
					int r = i+k*dir[0];
					int c = j+k*dir[1];
					if (r<0 || r>=rows || c<0 || c>=columns || board[r][c]!=s) 
						break;
					k++;
				}
				if (k==3) return true;
			}
		}
	}
	return false;
}

bool PyramidXO::is_lose(const bgf::Player<char>& player) const {    
	char s = (player.get_symbol()=='X') ? 'O' : 'X';
	const int dirs[4][2] = {{0,1}, {1,0}, {1,1}, {1,-1}};
	for (int i=0; i<rows; i++) {
		for (int j=0; j<columns; j++) {
			for (const auto& dir : dirs) {
				int k=0;
				while (k<3) {
					int r = i+k*dir[0];
					int c = j+k*dir[1];
					if (r<0 || r>=rows || c<0 || c>=columns || board[r][c]!=s) 
						break;
					k++;
				}
				if (k==3) return true;
			}
		}
	}
	return false;
}

bool PyramidXO::is_draw(const bgf::Player<char>& player) const {  
	return n_moves==9 && is_win(player)==is_lose(player);
}

std::vector<bgf::Move<char>> PyramidXO::get_valid_moves(char symbol) const {
	std::vector<bgf::Move<char>> moves;
	moves.reserve(9-n_moves);

	for (int i=0; i<rows; i++) {
		for (int j=0; j<columns; j++) { 
			if (board[i][j]==BLANK && abs(j-2)<=i) {
				moves.emplace_back(i, j, symbol);
			}
		}
	}

	return moves;
}

bool PyramidXO::undo_move(const bgf::Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();
	
	if (!in_bounds(x, y) || board[x][y] == BLANK) {
		return false;
	}

	board[x][y] = BLANK;
	n_moves--;
	return true;
}

std::unique_ptr<bgf::Board<char>> PyramidXO::clone() const {
	return std::make_unique<PyramidXO>(*this);
}

char PyramidXOMinimaxPlayer::opponent_symbol() const {
	return (this->symbol == 'X') ? 'O' : 'X';
}

int PyramidXOMinimaxPlayer::negamax(bgf::Board<char>& sim_board, int depth, int alpha, int beta) const {
	char curr = (depth%2==0) ? this->symbol : opponent_symbol();
	char other = (depth%2==0) ? opponent_symbol() : this->symbol;

	bgf::Player<char> prev(this->name, other, bgf::PlayerType::AI);

	if (sim_board.is_win(prev)) return -(100-depth);
	if (sim_board.is_draw(prev)) return 0;

	for (const auto& move : sim_board.get_valid_moves(curr)) {
		sim_board.update_board(move);
		int score = -negamax(sim_board, depth + 1, -beta, -alpha);
		sim_board.undo_move(move);

		if (score >= beta) return beta;
		alpha = std::max(alpha, score);
	}
	return alpha;
}

PyramidXOMinimaxPlayer::PyramidXOMinimaxPlayer(std::string name, char symbol) : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>> PyramidXOMinimaxPlayer::choose_move() {
	const bgf::Board<char>* board = this->get_board_ptr();
	if (!board) return std::nullopt;

	std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
	if(!sim_board) return std::nullopt;

	std::vector<bgf::Move<char>> moves = sim_board->get_valid_moves(this->symbol);
	if (moves.empty()) return std::nullopt;
	
	std::optional<bgf::Move<char>> best_move = std::nullopt;
	int best_score = -1000;

    for (const auto& move : moves) {
        sim_board->update_board(move);
        int score = -negamax(*sim_board, 1, -1000, -best_score);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}


PyramidXOConsoleUI::PyramidXOConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

void PyramidXOConsoleUI::display_board_matrix(const std::vector<std::vector<char>> &matrix) const {
	if (matrix.empty() || matrix[0].empty()) return;
	
	int rows = static_cast<int>(matrix.size());
	int cols = static_cast<int>(matrix[0].size());
	int step = 1;

	std::cout << "\n    ";
	for (int j = 0; j < cols; ++j)
		std::cout << std::setw(cell_width + 1) << j;
	std::cout << "\n   " << std::string((cell_width + 2) * ((5-step)/2), ' ')
			  << std::string((cell_width + 2) * (step), '-') << "\n";
	step+=2;
	for (int i = 0; i < rows; ++i) {
		std::cout << std::setw(2) << i << (i==2 ? " |" : "  ");
		for (int j = 0; j < cols; ++j) {
			if (abs(j-2)<=i)
				std::cout << std::setw(cell_width) << matrix[i][j] << " |";
			else 
				std::cout << std::string(cell_width + 1, ' ') << (abs(j-1)<=i ? '|' : ' ');
		}
		std::cout << "\n   " << std::string((cell_width + 2) * ((5-step)/2), ' ')
				  << std::string((cell_width + 2) * (step), '-') << "\n";
		step=std::min(step+2,5);
		}
	std::cout << std::endl;
        
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidXOConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<PyramidXOMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return { 
		create_player("Player X", 'X'), 
		create_player("Player O", 'O') 
	};
}

std::optional<bgf::Move<char>> PyramidXOConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x (0 to 2) and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 4 || abs(y-2)>x) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Try again: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
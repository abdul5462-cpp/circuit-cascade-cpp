#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <windows.h>

using namespace std;

int main() {
	srand(time(0));
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);

	const int ROWS = 8;
	const int COLS = 8;
	int dRow[4] = { -1, 0, 1, 0 };
	int dCol[4] = { 0, 1, 0, -1 };

	bool baseOpen[6][4] = {
		{ true, false, true, false },
		{ true, true, false, false },
		{ true, true, true, false },
		{ true, true, true, true },
		{ true, true, true, true },
		{ true, true, true, true }
	};

	string levelNames[3] = { "First Spark", "Twin Cells", "Power Grid" };
	int levelMoves[3] = { 25, 22, 20 };
	int levelTarget[3] = { 400, 1000, 1800 };
	int levelHints[3] = { 3, 3, 2 };

	string levelLayout[3][8] = {
		{ "????????", "????????", "????????", "S??????B",
		"????????", "????????", "????????", "????????" },
		{ "???????B", "????????", "????????", "????????",
		"S???????", "????????", "????????", "???????B" },
		{ "B??????B", "????????", "????????", "???S????",
		"????????", "????????", "????????", "???B????" }
	};

	string highNames[5];
	int highScores[5];
	int highLevels[5];
	int scoreCount = 0;

	ifstream in("highscores.txt");
	if (in) {
		while (scoreCount < 5 && in >> highScores[scoreCount] >> highLevels[scoreCount]) {
			in.ignore();
			getline(in, highNames[scoreCount]);
			scoreCount++;
		}
		in.close();
	}

	SetConsoleTextAttribute(h, 14);
	cout << "\n   C I R C U I T   C A S C A D E\n";
	SetConsoleTextAttribute(h, 8);
	cout << "\n A Project By Abdul Hanan And Faizan Imtiaz. \n\n";
	
	SetConsoleTextAttribute(h, 7);

	cout << "   Connect the source to the batteries. Trigger cascades.\n\n";

	string playerName;
	cout << "Enter your name: ";
	getline(cin, playerName);
	if (playerName == "") playerName = "Player";
	cout << "Welcome, " << playerName << "!\n";

	while (true) {
		cout << "\nMAIN MENU\n"
			<< "  1. Play a level\n"
			<< "  2. How to play\n"
			<< "  3. High scores\n"
			<< "  0. Exit\n"
			<< "Choice: ";
	/*	Using choice so that user can decide where to go*/
		int choice;
		if (!(cin >> choice)) {
			cin.clear();
			cin.ignore(1000, '\n');
			continue;
		}

		if (choice == 0) {
			break;
		}
		else if (choice == 2) {
			cout <<"\n You Could Click on Play But Since You Chosed \n"  
				
				<< "\n--- HOW TO PLAY ---\n"
				<< "1. Connect Source (S) to Battery (B) on the 8x8 grid.\n"
				<< "2. Commands:\n"
				<< "   R row col         -> Rotate tile clockwise (Example: R 4 2)\n"
				<< "   S row col U/D/L/R -> Swap tile with neighbor (Example: S 4 2 R)\n"
				<< "   H                 -> Get a hint\n"
				<< "   Q                 -> Quit level\n"
				<< "3. Reach the target score before moves run out!\n\n";
		}
		else if (choice == 3) {
			cout << "\n--- HIGH SCORES ---\n";
			if (scoreCount == 0) {
				cout << "No levels completed yet.\n";
			}
			else {
				cout << "Rank\tName\t\tScore\tLevel\n";
				for (int i = 0; i < scoreCount; i++) {
					cout << i + 1 << "\t" << highNames[i] << "\t\t" << highScores[i] << "\t" << highLevels[i] + 1 << endl;
				}
			}
		}
		/*The Main Game Logic Starts from Here*/
		else if (choice == 1) {
			cout << "\nCHOOSE A LEVEL\n";
			for (int i = 0; i < 3; i++) {
				cout << "  " << i + 1 << ". " << levelNames[i]
					<< " (Moves: " << levelMoves[i]
					<< ", Target: " << levelTarget[i] << ")\n";
			}
			cout << "  0. Back\nChoice: ";
			int lvl;
			cin >> lvl;
			if (lvl < 1 || lvl > 3) continue;

			int level = lvl - 1;
			int type[8][8], rot[8][8];
			bool powered[8][8];
			int batteries = 0;
			int tries = 0;

			do {
				for (int r = 0; r < ROWS; r++) {
					for (int c = 0; c < COLS; c++) {
						char ch = levelLayout[level][r][c];
						if (ch == 'S') {
							type[r][c] = 4;
							rot[r][c] = 0;
						}
						else if (ch == 'B') {
							type[r][c] = 5;
							rot[r][c] = 0;
						}
						else {
							int pick = rand() % 100;
							if (pick < 30) type[r][c] = 0;
							else if (pick < 65) type[r][c] = 1;
							else if (pick < 90) type[r][c] = 2;
							else type[r][c] = 3;
							rot[r][c] = rand() % 4;
						}
					}
				}

				int qRow[64], qCol[64], head = 0, tail = 0;
				for (int r = 0; r < ROWS; r++) {
					for (int c = 0; c < COLS; c++) {
						powered[r][c] = false;
						if (type[r][c] == 4) {
							powered[r][c] = true;
							qRow[tail] = r;
							qCol[tail] = c;
							tail++;
						}
					}
				}
				while (head < tail) {
					int r = qRow[head], c = qCol[head];
					head++;
					for (int d = 0; d < 4; d++) {
						int nr = r + dRow[d], nc = c + dCol[d];
						if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS && !powered[nr][nc]) {
							int idx1 = (d - rot[r][c] + 4) % 4;
							int opp = (d + 2) % 4;
							int idx2 = (opp - rot[nr][nc] + 4) % 4;
							if (baseOpen[type[r][c]][idx1] && baseOpen[type[nr][nc]][idx2]) {
								powered[nr][nc] = true;
								qRow[tail] = nr;
								qCol[tail] = nc;
								tail++;
							}
						}
					}
				}
				batteries = 0;
				for (int r = 0; r < ROWS; r++)
					for (int c = 0; c < COLS; c++)
						if (powered[r][c] && type[r][c] == 5) batteries++;

				tries++;
			} while (batteries > 0 && tries < 500);

			int movesLeft = levelMoves[level];
			int score = 0;
			int hints = levelHints[level];
			int bestStage = 0;
			int cascades = 0;
			bool quitLevel = false;

			while (movesLeft > 0 && score < levelTarget[level]) {
				int qRow[64], qCol[64], head = 0, tail = 0;
				for (int r = 0; r < ROWS; r++) {
					for (int c = 0; c < COLS; c++) {
						powered[r][c] = false;
						if (type[r][c] == 4) {
							powered[r][c] = true;
							qRow[tail] = r;
							qCol[tail] = c;
							tail++;
						}
					}
				}
				while (head < tail) {
					int r = qRow[head], c = qCol[head];
					head++;
					for (int d = 0; d < 4; d++) {
						int nr = r + dRow[d], nc = c + dCol[d];
						if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS && !powered[nr][nc]) {
							int idx1 = (d - rot[r][c] + 4) % 4;
							int opp = (d + 2) % 4;
							int idx2 = (opp - rot[nr][nc] + 4) % 4;
							if (baseOpen[type[r][c]][idx1] && baseOpen[type[nr][nc]][idx2]) {
								powered[nr][nc] = true;
								qRow[tail] = nr;
								qCol[tail] = nc;
								tail++;
							}
						}
					}
				}

				cout << "\n==============================================================\n";
				SetConsoleTextAttribute(h, 15);
				cout << " LEVEL " << level + 1 << ": " << levelNames[level] << "        Player: " << playerName << endl;
				SetConsoleTextAttribute(h, 7);
				cout << " Moves left: " << movesLeft << "/" << levelMoves[level]
					<< "    Score: " << score << " / " << levelTarget[level]
					<< "    Hints: " << hints << endl;
				cout << "==============================================================\n";

				cout << "      ";
				for (int c = 0; c < COLS; c++) cout << "  " << c + 1 << "   ";
				cout << endl;

				for (int r = 0; r < ROWS; r++) {
					for (int line = 0; line < 3; line++) {
						if (line == 1) cout << " " << r + 1 << "   ";
						else cout << "     ";

						for (int c = 0; c < COLS; c++) {
							int t = type[r][c];
							bool lit = powered[r][c];
							bool fixed = (t == 4 || t == 5);
							bool arm[4];
							bool conn[4];

							for (int d = 0; d < 4; d++) {
								arm[d] = fixed ? false : baseOpen[t][(d - rot[r][c] + 4) % 4];
								conn[d] = false;
								int nr = r + dRow[d], nc = c + dCol[d];
								if (arm[d] && nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS) {
									int opp = (d + 2) % 4;
									if (baseOpen[type[nr][nc]][(opp - rot[nr][nc] + 4) % 4]) conn[d] = true;
								}
							}

							if (line == 0) {
								cout << "  ";
								if (arm[0]) {
									SetConsoleTextAttribute(h, lit ? (conn[0] ? 14 : 12) : 7);
									cout << "|";
									SetConsoleTextAttribute(h, 7);
								}
								else cout << " ";
								cout << "  ";
							}
							else if (line == 2) {
								cout << "  ";
								if (arm[2]) {
									SetConsoleTextAttribute(h, lit ? (conn[2] ? 14 : 12) : 7);
									cout << "|";
									SetConsoleTextAttribute(h, 7);
								}
								else cout << " ";
								cout << "  ";
							}
							else {
								if (arm[3]) {
									SetConsoleTextAttribute(h, lit ? (conn[3] ? 14 : 12) : 7);
									cout << "--";
									SetConsoleTextAttribute(h, 7);
								}
								else cout << "  ";

								if (t == 4) {
									SetConsoleTextAttribute(h, 95);
									cout << "S";
								}
								else if (t == 5) {
									SetConsoleTextAttribute(h, lit ? 176 : 160);
									cout << "B";
								}
								else {
									SetConsoleTextAttribute(h, lit ? 14 : 7);
									cout << "+";
								}
								SetConsoleTextAttribute(h, 7);

								if (arm[1]) {
									SetConsoleTextAttribute(h, lit ? (conn[1] ? 14 : 12) : 7);
									cout << "--";
									SetConsoleTextAttribute(h, 7);
								}
								else cout << "  ";
							}
							cout << " ";
						}
						cout << endl;
					}
				}

				cout << "\nCommands: R row col | S row col U/D/L/R | H | Q\n > ";
				string cmd;
				cin >> cmd;
				for (int i = 0; i < cmd.length(); i++) cmd[i] = toupper(cmd[i]);

				bool moved = false;

				if (cmd == "R") {
					int r, c;
					if (!(cin >> r >> c)) {
						cin.clear();
						cin.ignore(1000, '\n');
						cout << "Invalid input! Example: R 4 2\n";
						continue;
					}
					r--; c--;
					if (r < 0 || r >= ROWS || c < 0 || c >= COLS || type[r][c] == 4 || type[r][c] == 5) {
						cout << "Cannot rotate that tile.\n";
						continue;
					}
					rot[r][c] = (rot[r][c] + 1) % 4;
					movesLeft--;
					moved = true;
				}
				else if (cmd == "S") {
					int r, c;
					char dirChar;
					if (!(cin >> r >> c >> dirChar)) {
						cin.clear();
						cin.ignore(1000, '\n');
						cout << "Invalid input! Example: S 4 2 R\n";
						continue;
					}
					r--; c--;
					dirChar = toupper(dirChar);
					int dir = -1;
					if (dirChar == 'U') dir = 0;
					else if (dirChar == 'R') dir = 1;
					else if (dirChar == 'D') dir = 2;
					else if (dirChar == 'L') dir = 3;

					int r2 = r + dRow[dir];
					int c2 = c + dCol[dir];

					if (dir == -1 || r < 0 || r >= ROWS || c < 0 || c >= COLS ||
						r2 < 0 || r2 >= ROWS || c2 < 0 || c2 >= COLS ||
						type[r][c] == 4 || type[r][c] == 5 || type[r2][c2] == 4 || type[r2][c2] == 5) {
						cout << "Invalid swap!\n";
						continue;
					}

					int tempT = type[r][c]; type[r][c] = type[r2][c2]; type[r2][c2] = tempT;
					int tempR = rot[r][c]; rot[r][c] = rot[r2][c2]; rot[r2][c2] = tempR;
					movesLeft--;
					moved = true;
				}
				else if (cmd == "H") {
					if (hints <= 0) {
						cout << "No hints left!\n";
					}
					else {
						int qR[64], qC[64], hd = 0, tl = 0;
						bool p[8][8];
						for (int i = 0; i < ROWS; i++)
							for (int j = 0; j < COLS; j++) {
								p[i][j] = (type[i][j] == 4);
								if (p[i][j]) { qR[tl] = i; qC[tl] = j; tl++; }
							}
						while (hd < tl) {
							int cr = qR[hd], cc = qC[hd]; hd++;
							for (int d = 0; d < 4; d++) {
								int nr = cr + dRow[d], nc = cc + dCol[d];
								if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS && !p[nr][nc]) {
									if (baseOpen[type[cr][cc]][(d - rot[cr][cc] + 4) % 4] &&
										baseOpen[type[nr][nc]][((d + 2) % 4 - rot[nr][nc] + 4) % 4]) {
										p[nr][nc] = true; qR[tl] = nr; qC[tl] = nc; tl++;
									}
								}
							}
						}
						int bestTiles = 0;
						for (int i = 0; i < ROWS; i++)
							for (int j = 0; j < COLS; j++)
								if (p[i][j] && type[i][j] != 4 && type[i][j] != 5) bestTiles++;

						string bestMove = "";
						bool completes = false;
						int tType[8][8], tRot[8][8];

						for (int r = 0; r < ROWS; r++) {
							for (int c = 0; c < COLS; c++) {
								if (type[r][c] != 4 && type[r][c] != 5 && type[r][c] != 3) {
									for (int i = 0; i < ROWS; i++)
										for (int j = 0; j < COLS; j++) { tType[i][j] = type[i][j]; tRot[i][j] = rot[i][j]; }
									tRot[r][c] = (tRot[r][c] + 1) % 4;

									hd = 0; tl = 0;
									for (int i = 0; i < ROWS; i++)
										for (int j = 0; j < COLS; j++) {
											p[i][j] = (tType[i][j] == 4);
											if (p[i][j]) { qR[tl] = i; qC[tl] = j; tl++; }
										}
									while (hd < tl) {
										int cr = qR[hd], cc = qC[hd]; hd++;
										for (int d = 0; d < 4; d++) {
											int nr = cr + dRow[d], nc = cc + dCol[d];
											if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS && !p[nr][nc]) {
												if (baseOpen[tType[cr][cc]][(d - tRot[cr][cc] + 4) % 4] &&
													baseOpen[tType[nr][nc]][((d + 2) % 4 - tRot[nr][nc] + 4) % 4]) {
													p[nr][nc] = true; qR[tl] = nr; qC[tl] = nc; tl++;
												}
											}
										}
									}
									int bCount = 0, wCount = 0;
									for (int i = 0; i < ROWS; i++)
										for (int j = 0; j < COLS; j++)
											if (p[i][j]) {
												if (tType[i][j] == 5) bCount++;
												else if (tType[i][j] != 4) wCount++;
											}

									if (bCount > 0 && !completes) {
										completes = true;
										bestMove = "R " + to_string(r + 1) + " " + to_string(c + 1);
									}
									else if (!completes && wCount > bestTiles) {
										bestTiles = wCount;
										bestMove = "R " + to_string(r + 1) + " " + to_string(c + 1);
									}
								}

								for (int dir = 1; dir <= 2; dir++) {
									int r2 = r + dRow[dir], c2 = c + dCol[dir];
									if (r2 < 0 || r2 >= ROWS || c2 < 0 || c2 >= COLS) continue;
									if (type[r][c] == 4 || type[r][c] == 5 || type[r2][c2] == 4 || type[r2][c2] == 5) continue;

									for (int i = 0; i < ROWS; i++)
										for (int j = 0; j < COLS; j++) { tType[i][j] = type[i][j]; tRot[i][j] = rot[i][j]; }
									int tmp1 = tType[r][c]; tType[r][c] = tType[r2][c2]; tType[r2][c2] = tmp1;
									int tmp2 = tRot[r][c]; tRot[r][c] = tRot[r2][c2]; tRot[r2][c2] = tmp2;

									hd = 0; tl = 0;
									for (int i = 0; i < ROWS; i++)
										for (int j = 0; j < COLS; j++) {
											p[i][j] = (tType[i][j] == 4);
											if (p[i][j]) { qR[tl] = i; qC[tl] = j; tl++; }
										}
									while (hd < tl) {
										int cr = qR[hd], cc = qC[hd]; hd++;
										for (int d = 0; d < 4; d++) {
											int nr = cr + dRow[d], nc = cc + dCol[d];
											if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS && !p[nr][nc]) {
												if (baseOpen[tType[cr][cc]][(d - tRot[cr][cc] + 4) % 4] &&
													baseOpen[tType[nr][nc]][((d + 2) % 4 - tRot[nr][nc] + 4) % 4]) {
													p[nr][nc] = true; qR[tl] = nr; qC[tl] = nc; tl++;
												}
											}
										}
									}
									int bCount = 0, wCount = 0;
									for (int i = 0; i < ROWS; i++)
										for (int j = 0; j < COLS; j++)
											if (p[i][j]) {
												if (tType[i][j] == 5) bCount++;
												else if (tType[i][j] != 4) wCount++;
											}

									char dirC = (dir == 1) ? 'R' : 'D';
									if (bCount > 0 && !completes) {
										completes = true;
										bestMove = "S " + to_string(r + 1) + " " + to_string(c + 1) + " " + dirC;
									}
									else if (!completes && wCount > bestTiles) {
										bestTiles = wCount;
										bestMove = "S " + to_string(r + 1) + " " + to_string(c + 1) + " " + dirC;
									}
								}
							}
						}

						SetConsoleTextAttribute(h, 11);
						if (bestMove == "") cout << "\n No hint available.\n";
						else if (completes) cout << "\n Hint: " << bestMove << " completes a circuit!\n";
						else cout << "\n Hint: " << bestMove << " grows the network to " << bestTiles << " tiles.\n";
						SetConsoleTextAttribute(h, 7);
						hints--;
					}
				}
				else if (cmd == "Q") {
					char confirm;
					cout << "Quit level? (Y/N): ";
					cin >> confirm;
					if (toupper(confirm) == 'Y') {
						quitLevel = true;
						break;
					}
				}
				else {
					cin.ignore(1000, '\n');
					cout << "Unknown command!\n";
				}

				if (moved) {
					int stage = 0;
					while (stage < 10) {
						int qRow[64], qCol[64], head = 0, tail = 0;
						for (int r = 0; r < ROWS; r++) {
							for (int c = 0; c < COLS; c++) {
								powered[r][c] = false;
								if (type[r][c] == 4) {
									powered[r][c] = true;
									qRow[tail] = r;
									qCol[tail] = c;
									tail++;
								}
							}
						}
						while (head < tail) {
							int r = qRow[head], c = qCol[head];
							head++;
							for (int d = 0; d < 4; d++) {
								int nr = r + dRow[d], nc = c + dCol[d];
								if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS && !powered[nr][nc]) {
									int idx1 = (d - rot[r][c] + 4) % 4;
									int opp = (d + 2) % 4;
									int idx2 = (opp - rot[nr][nc] + 4) % 4;
									if (baseOpen[type[r][c]][idx1] && baseOpen[type[nr][nc]][idx2]) {
										powered[nr][nc] = true;
										qRow[tail] = nr;
										qCol[tail] = nc;
										tail++;
									}
								}
							}
						}

						int bCount = 0, tiles = 0;
						for (int r = 0; r < ROWS; r++) {
							for (int c = 0; c < COLS; c++) {
								if (powered[r][c]) {
									if (type[r][c] == 5) bCount++;
									else if (type[r][c] != 4) tiles++;
								}
							}
						}

						if (bCount == 0) break;

						stage++;
						int mult = (stage > 3) ? 3 : stage;
						int points = tiles * 10 * mult + 100 * bCount;
						score += points;
						if (stage > bestStage) bestStage = stage;

						SetConsoleTextAttribute(h, stage == 1 ? 10 : 13);
						cout << (stage == 1 ? "\n  CIRCUIT! " : "\n  CASCADE! ");
						SetConsoleTextAttribute(h, 7);
						cout << "Stage " << stage << ": " << tiles << " tiles x 10 x" << mult
							<< " + 100 x " << bCount << " = " << points << " points\n";

						for (int r = 0; r < ROWS; r++) {
							for (int c = 0; c < COLS; c++) {
								if (powered[r][c] && type[r][c] != 4 && type[r][c] != 5) {
									int pick = rand() % 100;
									if (pick < 30) type[r][c] = 0;
									else if (pick < 65) type[r][c] = 1;
									else if (pick < 90) type[r][c] = 2;
									else type[r][c] = 3;
									rot[r][c] = rand() % 4;
								}
							}
						}
					}
					if (stage > 1) cascades += stage - 1;
				}
			}

			if (quitLevel) continue;

			int qRow[64], qCol[64], head = 0, tail = 0;
			for (int r = 0; r < ROWS; r++) {
				for (int c = 0; c < COLS; c++) {
					powered[r][c] = false;
					if (type[r][c] == 4) {
						powered[r][c] = true;
						qRow[tail] = r;
						qCol[tail] = c;
						tail++;
					}
				}
			}
			while (head < tail) {
				int r = qRow[head], c = qCol[head];
				head++;
				for (int d = 0; d < 4; d++) {
					int nr = r + dRow[d], nc = c + dCol[d];
					if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS && !powered[nr][nc]) {
						int idx1 = (d - rot[r][c] + 4) % 4;
						int opp = (d + 2) % 4;
						int idx2 = (opp - rot[nr][nc] + 4) % 4;
						if (baseOpen[type[r][c]][idx1] && baseOpen[type[nr][nc]][idx2]) {
							powered[nr][nc] = true;
							qRow[tail] = nr;
							qCol[tail] = nc;
							tail++;
						}
					}
				}
			}

			cout << "      ";
			for (int c = 0; c < COLS; c++) cout << "  " << c + 1 << "   ";
			cout << endl;

			for (int r = 0; r < ROWS; r++) {
				for (int line = 0; line < 3; line++) {
					if (line == 1) cout << " " << r + 1 << "   ";
					else cout << "     ";

					for (int c = 0; c < COLS; c++) {
						int t = type[r][c];
						bool lit = powered[r][c];
						bool fixed = (t == 4 || t == 5);
						bool arm[4];
						bool conn[4];

						for (int d = 0; d < 4; d++) {
							arm[d] = fixed ? false : baseOpen[t][(d - rot[r][c] + 4) % 4];
							conn[d] = false;
							int nr = r + dRow[d], nc = c + dCol[d];
							if (arm[d] && nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS) {
								int opp = (d + 2) % 4;
								if (baseOpen[type[nr][nc]][(opp - rot[nr][nc] + 4) % 4]) conn[d] = true;
							}
						}

						if (line == 0) {
							cout << "  ";
							if (arm[0]) {
								SetConsoleTextAttribute(h, lit ? (conn[0] ? 14 : 12) : 7);
								cout << "|";
								SetConsoleTextAttribute(h, 7);
							}
							else cout << " ";
							cout << "  ";
						}
						else if (line == 2) {
							cout << "  ";
							if (arm[2]) {
								SetConsoleTextAttribute(h, lit ? (conn[2] ? 14 : 12) : 7);
								cout << "|";
								SetConsoleTextAttribute(h, 7);
							}
							else cout << " ";
							cout << "  ";
						}
						else {
							if (arm[3]) {
								SetConsoleTextAttribute(h, lit ? (conn[3] ? 14 : 12) : 7);
								cout << "--";
								SetConsoleTextAttribute(h, 7);
							}
							else cout << "  ";

							if (t == 4) {
								SetConsoleTextAttribute(h, 95);
								cout << "S";
							}
							else if (t == 5) {
								SetConsoleTextAttribute(h, lit ? 176 : 160);
								cout << "B";
							}
							else {
								SetConsoleTextAttribute(h, lit ? 14 : 7);
								cout << "+";
							}
							SetConsoleTextAttribute(h, 7);

							if (arm[1]) {
								SetConsoleTextAttribute(h, lit ? (conn[1] ? 14 : 12) : 7);
								cout << "--";
								SetConsoleTextAttribute(h, 7);
							}
							else cout << "  ";
						}
						cout << " ";
					}
					cout << endl;
				}
			}

			if (score >= levelTarget[level]) {
				int bonus = movesLeft * 10;
				int finalScore = score + bonus;
				SetConsoleTextAttribute(h, 10);
				cout << "\n *** LEVEL COMPLETE! ***\n";
				SetConsoleTextAttribute(h, 7);
				cout << " Score: " << score << " + Bonus: " << bonus << " = " << finalScore << endl;
				cout << " Best stage: " << bestStage << "   Cascades: " << cascades << endl;

				int pos = scoreCount;
				for (int i = 0; i < scoreCount; i++) {
					if (finalScore > highScores[i]) {
						pos = i;
						break;
					}
				}
				if (pos < 5) {
					if (scoreCount < 5) scoreCount++;
					for (int i = scoreCount - 1; i > pos; i--) {
						highNames[i] = highNames[i - 1];
						highScores[i] = highScores[i - 1];
						highLevels[i] = highLevels[i - 1];
					}
					highNames[pos] = playerName;
					highScores[pos] = finalScore;
					highLevels[pos] = level;

					ofstream out("highscores.txt");
					for (int i = 0; i < scoreCount; i++) {
						out << highScores[i] << " " << highLevels[i] << " " << highNames[i] << endl;
					}
					out.close();
					cout << "High score saved!\n";
				}
			}
			else {
				SetConsoleTextAttribute(h, 12);
				cout << "\n *** OUT OF MOVES ***\n";
				SetConsoleTextAttribute(h, 7);
				cout << " Final score: " << score << " (Target was " << levelTarget[level] << ")\n";
			}
		}
	}

	cout << "\nGoodbye, " << playerName << "!\n";
	system("pause");
	
}
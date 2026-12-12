
class Solution {
private:
    struct TrieNode {
        TrieNode* children[26];
        string word;

        TrieNode() {
            for (int i = 0; i < 26; i++) {
                children[i] = nullptr;
            }
            word = "";
        }
    };

    TrieNode* root = new TrieNode();

    int directions[5] = {0, 1, 0, -1, 0};

    void insert(string& word) {
        TrieNode* node = root;

        for (char ch : word) {
            int idx = ch - 'a';

            if (!node->children[idx]) {
                node->children[idx] = new TrieNode();
            }

            node = node->children[idx];
        }

        node->word = word;
    }

    void dfs(vector<vector<char>>& board,
             int r, int c,
             TrieNode* node,
             vector<string>& ans) {

        char ch = board[r][c];
        int idx = ch - 'a';

        TrieNode* next = node->children[idx];

        if (!next) return;

        // Found a complete word.
        if (next->word != "") {
            ans.push_back(next->word);

            // Avoid duplicate results.
            next->word = "";
        }

        // Mark current cell as visited.
        board[r][c] = '#';

        // Explore four directions.
        for (int k = 0; k < 4; k++) {
            int nr = r + directions[k];
            int nc = c + directions[k + 1];

            if (nr >= 0 && nr < board.size() &&
                nc >= 0 && nc < board[0].size() &&
                board[nr][nc] != '#') {

                dfs(board, nr, nc, next, ans);
            }
        }

        // Backtrack.
        board[r][c] = ch;
    }

public:
    vector<string> findWords(vector<vector<char>>& board,
                             vector<string>& words) {

        for (string& word : words) {
            insert(word);
        }

        vector<string> ans;

        int m = board.size();
        int n = board[0].size();

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                dfs(board, i, j, root, ans);
            }
        }

        return ans;
    }
};

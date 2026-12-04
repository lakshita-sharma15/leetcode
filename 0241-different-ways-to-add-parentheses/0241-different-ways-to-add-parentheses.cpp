class Solution {
private:
    unordered_map<string, vector<int>> memo;

public:
    vector<int> diffWaysToCompute(string expression) {
        // If the result is already computed for this expression, return it
        if (memo.find(expression) != memo.end()) {
            return memo[expression];
        }

        vector<int> results;
        int n = expression.length();

        for (int i = 0; i < n; i++) {
            char c = expression[i];
            // If we find an operator, split the expression into left and right sub-expressions
            if (c == '+' || c == '-' || c == '*') {
                string leftExpr = expression.substr(0, i);
                string rightExpr = expression.substr(i + 1);

                vector<int> leftResults = diffWaysToCompute(leftExpr);
                vector<int> rightResults = diffWaysToCompute(rightExpr);

                // Combine every possible result from left and right sub-expressions
                for (int l : leftResults) {
                    for (int r : rightResults) {
                        if (c == '+') {
                            results.push_back(l + r);
                        } else if (c == '-') {
                            results.push_back(l - r);
                        } else if (c == '*') {
                            results.push_back(l * r);
                        }
                    }
                }
            }
        }

        // If the expression contains no operators, it's just a single number
        if (results.empty()) {
            results.push_back(stoi(expression));
        }

        return memo[expression] = results;
    }
};
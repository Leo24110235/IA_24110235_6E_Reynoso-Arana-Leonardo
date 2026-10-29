#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct RuleInfo {
    std::string text;
    std::string formula;
};

struct AtomInfo {
    std::string symbol;
    std::string meaning;
    bool truth = true;
};

struct FormulaNode {
    std::string value;
    std::vector<FormulaNode> children;
};

namespace {
    std::string trim(const std::string& s) {
        const auto start = s.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) return "";
        const auto end = s.find_last_not_of(" \t\r\n");
        return s.substr(start, end - start + 1);
    }

    std::vector<std::string> splitBy(const std::string& s, const std::string& delim) {
        std::vector<std::string> parts;
        std::string copy = s;
        size_t pos = 0;
        while ((pos = copy.find(delim)) != std::string::npos) {
            std::string part = copy.substr(0, pos);
            if (!trim(part).empty()) parts.push_back(trim(part));
            copy.erase(0, pos + delim.length());
        }
        if (!trim(copy).empty()) parts.push_back(trim(copy));
        return parts;
    }

    std::string normalizeArgument(const std::string& text) {
        std::string out;
        for (unsigned char c : text) {
            if (std::isalnum(c) || c == ' ' || c == '-' || c == '_' || c == ',' || c == '.' || c == ';' || c == ':' || c == '?' || c == '!' || c > 127) {
                out += static_cast<char>(std::tolower(c));
            }
        }
        return trim(out);
    }

    void appendUtf8Codepoint(std::string& out, uint32_t codepoint) {
        if (codepoint <= 0x7F) {
            out.push_back(static_cast<char>(codepoint));
        } else if (codepoint <= 0x7FF) {
            out.push_back(static_cast<char>(0xC0 | ((codepoint >> 6) & 0x1F)));
            out.push_back(static_cast<char>(0x80 | (codepoint & 0x3F)));
        } else if (codepoint <= 0xFFFF) {
            out.push_back(static_cast<char>(0xE0 | ((codepoint >> 12) & 0x0F)));
            out.push_back(static_cast<char>(0x80 | ((codepoint >> 6) & 0x3F)));
            out.push_back(static_cast<char>(0x80 | (codepoint & 0x3F)));
        } else if (codepoint <= 0x10FFFF) {
            out.push_back(static_cast<char>(0xF0 | ((codepoint >> 18) & 0x07)));
            out.push_back(static_cast<char>(0x80 | ((codepoint >> 12) & 0x3F)));
            out.push_back(static_cast<char>(0x80 | ((codepoint >> 6) & 0x3F)));
            out.push_back(static_cast<char>(0x80 | (codepoint & 0x3F)));
        }
    }

    std::string getNextAtomSymbol(int& nextIndex) {
        static const std::string letters = "pqrstuvwxyz";
        if (nextIndex < static_cast<int>(letters.size())) {
            return std::string(1, letters[nextIndex++]);
        }
        return "a" + std::to_string(nextIndex++);
    }

    std::string parseProposition(std::string phrase,
                                std::map<std::string, std::string>& atomByPhrase,
                                std::map<std::string, std::string>& meaningByAtom,
                                int& nextIndex) {
        phrase = normalizeArgument(phrase);
        if (phrase.empty()) return "";

        if (phrase.rfind("no ", 0) == 0) {
            std::string inner = trim(phrase.substr(3));
            std::string innerFormula = parseProposition(inner, atomByPhrase, meaningByAtom, nextIndex);
            if (innerFormula.empty()) return "";
            return "!" + innerFormula;
        }

        if (phrase.find(" por lo tanto ") != std::string::npos) {
            const std::string marker = " por lo tanto ";
            const size_t pos = phrase.find(marker);
            if (pos != std::string::npos) {
                std::string left = trim(phrase.substr(0, pos));
                std::string right = trim(phrase.substr(pos + marker.length()));
                if (!left.empty() && !right.empty()) {
                    return "(" + parseProposition(left, atomByPhrase, meaningByAtom, nextIndex)
                        + " -> " + parseProposition(right, atomByPhrase, meaningByAtom, nextIndex) + ")";
                }
            }
        }

        if (phrase.find(" por lo tanto ") != std::string::npos || phrase.find(" por ende ") != std::string::npos || phrase.find(" luego ") != std::string::npos) {
            std::vector<std::string> markers = {" por lo tanto ", " por ende ", " luego "};
            for (const auto& marker : markers) {
                const size_t pos = phrase.find(marker);
                if (pos != std::string::npos) {
                    std::string left = trim(phrase.substr(0, pos));
                    std::string right = trim(phrase.substr(pos + marker.length()));
                    if (!left.empty() && !right.empty()) {
                        if (left.rfind("si ", 0) == 0) left = trim(left.substr(3));
                        return "(" + parseProposition(left, atomByPhrase, meaningByAtom, nextIndex)
                            + " -> " + parseProposition(right, atomByPhrase, meaningByAtom, nextIndex) + ")";
                    }
                }
            }
        }

        if (phrase.find(" porque ") != std::string::npos || phrase.find(" ya que ") != std::string::npos || phrase.find(" dado que ") != std::string::npos) {
            std::vector<std::string> markers = {" porque ", " ya que ", " dado que "};
            for (const auto& marker : markers) {
                const size_t pos = phrase.find(marker);
                if (pos != std::string::npos) {
                    std::string left = trim(phrase.substr(0, pos));
                    std::string right = trim(phrase.substr(pos + marker.length()));
                    if (!left.empty() && !right.empty()) {
                        if (left.rfind("si ", 0) == 0) left = trim(left.substr(3));
                        return "(" + parseProposition(right, atomByPhrase, meaningByAtom, nextIndex)
                            + " -> " + parseProposition(left, atomByPhrase, meaningByAtom, nextIndex) + ")";
                    }
                }
            }
        }

        if (phrase.find("si y solo si") != std::string::npos) {
            const std::string marker = "si y solo si";
            const size_t pos = phrase.find(marker);
            if (pos != std::string::npos) {
                std::string left = trim(phrase.substr(0, pos));
                std::string right = trim(phrase.substr(pos + marker.length()));
                if (!left.empty() && !right.empty()) {
                    return "(" + parseProposition(left, atomByPhrase, meaningByAtom, nextIndex)
                        + " <-> " + parseProposition(right, atomByPhrase, meaningByAtom, nextIndex) + ")";
                }
            }
        }

        if (phrase.find(" entonces ") != std::string::npos) {
            const auto pos = phrase.find(" entonces ");
            std::string left = trim(phrase.substr(0, pos));
            std::string right = trim(phrase.substr(pos + 10));
            if (!left.empty() && !right.empty()) {
                if (left == "si" || left.rfind("si ", 0) == 0) {
                    left = trim(left.substr(2));
                }
                return "(" + parseProposition(left, atomByPhrase, meaningByAtom, nextIndex)
                    + " -> " + parseProposition(right, atomByPhrase, meaningByAtom, nextIndex) + ")";
            }
        }

        if (phrase.rfind("si ", 0) == 0 && phrase.find(" entonces ") != std::string::npos) {
            const auto pos = phrase.find(" entonces ");
            std::string left = trim(phrase.substr(3, pos - 3));
            std::string right = trim(phrase.substr(pos + 10));
            if (!left.empty() && !right.empty()) {
                return "(" + parseProposition(left, atomByPhrase, meaningByAtom, nextIndex)
                    + " -> " + parseProposition(right, atomByPhrase, meaningByAtom, nextIndex) + ")";
            }
        }

        if (phrase.find(" y ") != std::string::npos || phrase.find(" e ") != std::string::npos || phrase.find(" pero ") != std::string::npos || phrase.find(" aunque ") != std::string::npos) {
            std::vector<std::string> parts;
            const std::vector<std::string> delims = {" y ", " e ", " pero ", " aunque "};
            for (const auto& delim : delims) {
                if (phrase.find(delim) != std::string::npos) {
                    const auto p = splitBy(phrase, delim);
                    if (p.size() >= 2) {
                        parts = p;
                        break;
                    }
                }
            }
            if (!parts.empty() && parts.size() >= 2) {
                std::string out = "(" + parseProposition(parts[0], atomByPhrase, meaningByAtom, nextIndex);
                for (size_t i = 1; i < parts.size(); ++i) {
                    out += " & " + parseProposition(parts[i], atomByPhrase, meaningByAtom, nextIndex);
                }
                out += ")";
                return out;
            }
        }

        if (phrase.find(" o ") != std::string::npos || phrase.find(" u ") != std::string::npos) {
            std::vector<std::string> parts;
            const std::vector<std::string> delims = {" o ", " u "};
            for (const auto& delim : delims) {
                if (phrase.find(delim) != std::string::npos) {
                    const auto p = splitBy(phrase, delim);
                    if (p.size() >= 2) {
                        parts = p;
                        break;
                    }
                }
            }
            if (!parts.empty() && parts.size() >= 2) {
                std::string out = "(" + parseProposition(parts[0], atomByPhrase, meaningByAtom, nextIndex);
                for (size_t i = 1; i < parts.size(); ++i) {
                    out += " | " + parseProposition(parts[i], atomByPhrase, meaningByAtom, nextIndex);
                }
                out += ")";
                return out;
            }
        }

        if (atomByPhrase.count(phrase)) {
            return atomByPhrase[phrase];
        }

        std::string atom = getNextAtomSymbol(nextIndex);
        atomByPhrase[phrase] = atom;
        meaningByAtom[atom] = phrase;
        return atom;
    }

    std::vector<RuleInfo> parseInput(const std::string& rawText) {
        std::vector<RuleInfo> rules;
        std::map<std::string, std::string> atomByPhrase;
        std::map<std::string, std::string> meaningByAtom;
        int nextIndex = 0;

        std::string text = rawText;
        std::replace(text.begin(), text.end(), ';', '\n');

        auto lines = splitBy(text, "\n");
        for (const auto& line : lines) {
            std::string sentence = trim(line);
            if (sentence.empty()) continue;
            std::string formula = parseProposition(sentence, atomByPhrase, meaningByAtom, nextIndex);
            rules.push_back({sentence, formula});
        }

        return rules;
    }

    std::vector<AtomInfo> buildAtomList(const std::map<std::string, std::string>& atomByPhrase,
                                       const std::map<std::string, std::string>& meaningByAtom) {
        std::vector<AtomInfo> atoms;
        std::map<std::string, std::string> ordered;
        for (const auto& [phrase, symbol] : atomByPhrase) {
            ordered[symbol] = phrase;
        }
        for (const auto& [symbol, phrase] : ordered) {
            atoms.push_back({symbol, phrase, true});
        }
        return atoms;
    }

    const std::vector<std::string> FONT_CANDIDATES = {
        "C:/Windows/Fonts/consola.ttf",
        "C:/Windows/Fonts/CascadiaMono.ttf",
        "C:/msys64/ucrt64/share/fonts/TTF/DejaVuSansMono.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf",
        "/usr/share/fonts/truetype/liberation2/LiberationMono-Regular.ttf"
    };

    sf::Font loadFont() {
        sf::Font font;
        for (const auto& path : FONT_CANDIDATES) {
            if (font.openFromFile(path)) {
                return font;
            }
        }
        throw std::runtime_error("No se pudo cargar la fuente del proyecto.");
    }

    sf::Text makeText(const sf::Font& font, const std::string& text, unsigned int size,
                      const sf::Color& color, float x, float y, bool bold = false) {
        sf::Text t(font, text, size);
        t.setFillColor(color);
        t.setPosition({x, y});
        if (bold) {
            t.setStyle(sf::Text::Style::Bold);
        }
        return t;
    }

    bool isInside(const sf::RenderWindow& window, const sf::FloatRect& rect, const sf::Vector2i& mousePos) {
        const sf::Vector2f mousePosition = window.mapPixelToCoords(mousePos, window.getDefaultView());
        return rect.contains(mousePosition);
    }

    std::string wrapInputText(const std::string& rawText, const sf::Font& font, unsigned int size, float maxWidth) {
        std::string result;
        std::string currentLine;
        std::string currentWord;

        auto flushCurrentLine = [&]() {
            if (!currentLine.empty()) {
                if (!result.empty()) result += "\n";
                result += currentLine;
                currentLine.clear();
            }
        };

        auto flushWord = [&]() {
            if (currentWord.empty()) return;
            sf::Text tester(font, currentLine + currentWord, size);
            tester.setFillColor(sf::Color::White);
            if (!currentLine.empty() && tester.getLocalBounds().size.x > maxWidth) {
                flushCurrentLine();
            }
            currentLine += currentWord;
            currentWord.clear();
        };

        for (char ch : rawText) {
            if (ch == '\n') {
                flushWord();
                flushCurrentLine();
                continue;
            }

            if (ch == ' ') {
                flushWord();
                currentLine += ' ';
                continue;
            }

            currentWord += ch;
        }

        flushWord();
        if (!currentLine.empty()) {
            if (!result.empty()) result += "\n";
            result += currentLine;
        }

        return result;
    }

    std::vector<std::string> wrapTextToLines(const std::string& text, const sf::Font& font, unsigned int size, float maxWidth) {
        std::vector<std::string> lines;
        std::string current;
        std::string word;

        auto pushCurrent = [&]() {
            if (!current.empty()) {
                lines.push_back(current);
                current.clear();
            }
        };

        auto pushWord = [&](const std::string& value) {
            if (value.empty()) return;
            sf::Text tester(font, value, size);
            if (tester.getLocalBounds().size.x > maxWidth && !current.empty()) {
                pushCurrent();
            }
            if (tester.getLocalBounds().size.x > maxWidth) {
                std::string chunk;
                for (char ch : value) {
                    std::string candidate = chunk + ch;
                    sf::Text chunkTester(font, candidate, size);
                    if (!chunk.empty() && chunkTester.getLocalBounds().size.x > maxWidth) {
                        lines.push_back(chunk);
                        chunk.clear();
                    }
                    chunk += ch;
                }
                if (!chunk.empty()) {
                    current = chunk;
                }
                return;
            }
            if (current.empty()) {
                current = value;
            } else {
                current += " " + value;
            }
        };

        for (char ch : text) {
            if (ch == '\n') {
                pushCurrent();
                continue;
            }
            if (ch == ' ' || ch == '\t') {
                if (!word.empty()) {
                    std::string candidate = current.empty() ? word : current + " " + word;
                    sf::Text tester(font, candidate, size);
                    if (!current.empty() && tester.getLocalBounds().size.x > maxWidth) {
                        pushCurrent();
                        current = word;
                    } else {
                        if (current.empty()) {
                            current = word;
                        } else {
                            current += " " + word;
                        }
                    }
                    word.clear();
                }
                if (!current.empty()) {
                    sf::Text tester(font, current, size);
                    if (tester.getLocalBounds().size.x > maxWidth) {
                        pushCurrent();
                    }
                }
                continue;
            }
            word += ch;
        }

        if (!word.empty()) {
            pushWord(word);
        }
        if (!current.empty()) {
            lines.push_back(current);
        }
        return lines.empty() ? std::vector<std::string>{""} : lines;
    }

    void drawWrappedText(sf::RenderWindow& window, const sf::Font& font,
                         const std::string& text, unsigned int size,
                         float x, float y, float maxWidth,
                         const sf::Color& color, float lineHeight = 22.0f,
                         bool bold = false) {
        auto lines = wrapTextToLines(text, font, size, maxWidth);
        float offsetY = 0.0f;
        for (const auto& line : lines) {
            auto rendered = makeText(font, line, size, color, x, y + offsetY, bold);
            window.draw(rendered);
            offsetY += lineHeight;
        }
    }

    sf::Vector2f getCursorPosition(const std::string& rawText, const sf::Font& font, unsigned int size, float maxWidth) {
        std::string currentLine;
        std::string currentWord;
        float x = 0.0f;
        float y = 0.0f;

        auto flushWord = [&]() {
            if (currentWord.empty()) return;
            sf::Text tester(font, currentLine + currentWord, size);
            if (!currentLine.empty() && tester.getLocalBounds().size.x > maxWidth) {
                y += 34.0f;
                x = 0.0f;
                currentLine.clear();
            }
            x = tester.getLocalBounds().size.x;
            currentLine += currentWord;
            currentWord.clear();
        };

        for (char ch : rawText) {
            if (ch == '\n') {
                flushWord();
                y += 34.0f;
                x = 0.0f;
                currentLine.clear();
                continue;
            }

            if (ch == ' ') {
                flushWord();
                currentLine += ' ';
                sf::Text tester(font, currentLine, size);
                if (tester.getLocalBounds().size.x > maxWidth) {
                    y += 34.0f;
                    x = 0.0f;
                    currentLine.clear();
                    currentLine = " ";
                }
                x = tester.getLocalBounds().size.x;
                continue;
            }

            currentWord += ch;
        }

        flushWord();
        return {x, y};
    }

    std::string stripOuterParentheses(const std::string& text) {
        std::string s = trim(text);
        while (!s.empty() && s.front() == '(' && s.back() == ')') {
            int depth = 0;
            bool wrapped = true;
            for (size_t i = 0; i < s.size(); ++i) {
                if (s[i] == '(') ++depth;
                else if (s[i] == ')') --depth;
                if (i + 1 < s.size() && depth == 0) {
                    wrapped = (i == s.size() - 1);
                    break;
                }
            }
            if (!wrapped) break;
            s = trim(s.substr(1, s.size() - 2));
        }
        return s;
    }

    size_t findTopLevelOperator(const std::string& text, const std::string& op) {
        std::string s = trim(text);
        int depth = 0;
        for (size_t i = 0; i < s.size(); ++i) {
            if (s[i] == '(') ++depth;
            else if (s[i] == ')') --depth;
            if (depth == 0 && s.compare(i, op.size(), op) == 0) {
                return i;
            }
        }
        return std::string::npos;
    }

    FormulaNode parseFormulaTree(const std::string& formula) {
        std::string s = stripOuterParentheses(trim(formula));
        if (s.empty()) return {"", {}};

        if (s.rfind("!", 0) == 0) {
            return {"!", {parseFormulaTree(s.substr(1))}};
        }

        const std::vector<std::string> ops = {" <-> ", " -> ", " & ", " | "};
        std::vector<std::pair<std::string, size_t>> matches;
        for (const auto& op : ops) {
            size_t pos = findTopLevelOperator(s, op);
            if (pos != std::string::npos) {
                matches.push_back({op, pos});
            }
        }

        if (!matches.empty()) {
            auto best = matches.front();
            for (const auto& candidate : matches) {
                if (candidate.second < best.second) best = candidate;
            }
            std::string op = best.first;
            size_t pos = best.second;
            std::string left = trim(s.substr(0, pos));
            std::string right = trim(s.substr(pos + op.size()));
            return {op, {parseFormulaTree(left), parseFormulaTree(right)}};
        }

        return {s, {}};
    }

    int getFormulaTreeDepth(const FormulaNode& node) {
        int depth = 0;
        for (const auto& child : node.children) {
            depth = std::max(depth, getFormulaTreeDepth(child));
        }
        return depth + 1;
    }

    float getTreeScrollLimit(const std::vector<RuleInfo>& rules, float panelHeight) {
        const std::string formula = rules.empty() ? "p" : rules.front().formula;
        const FormulaNode root = parseFormulaTree(formula);
        const float contentBottom = 70.0f + (getFormulaTreeDepth(root) - 1) * 130.0f + 26.0f + 15.0f;
        return std::max(0.0f, contentBottom - panelHeight);
    }

    float getTreeHorizontalScrollLimit(const std::vector<RuleInfo>& rules, float panelWidth) {
        const std::string formula = rules.empty() ? "p" : rules.front().formula;
        const FormulaNode root = parseFormulaTree(formula);
        const float maxHorizontalOffset = (getFormulaTreeDepth(root) - 1) * 150.0f;
        return std::max(0.0f, maxHorizontalOffset * 2.0f + 100.0f - panelWidth);
    }

    void drawFormulaNode(sf::RenderWindow& window, const sf::Font& font,
                         const FormulaNode& node, float cx, float cy,
                         float verticalStep, float leftLimit, float rightLimit,
                         const sf::Color& orange, const sf::Color& cyan) {
        if (node.value.empty()) return;

        float boxW = 100.0f;
        float boxH = 52.0f;
        sf::RectangleShape box({boxW, boxH});
        box.setPosition({cx - boxW / 2.0f, cy - boxH / 2.0f});
        box.setFillColor(sf::Color(17, 29, 36));
        box.setOutlineColor(node.value == "!" ? cyan : orange);
        box.setOutlineThickness(2.0f);
        window.draw(box);
        window.draw(makeText(font, node.value, 24, node.value == "!" ? cyan : orange,
                             cx - 28.0f, cy - 12.0f, true));

        if (node.children.size() == 2) {
            float leftX = std::max(leftLimit, cx - 150.0f);
            float rightX = std::min(rightLimit, cx + 150.0f);
            float childY = cy + verticalStep;

            sf::VertexArray branch(sf::PrimitiveType::Lines, 4);
            branch[0].position = {cx, cy + boxH / 2.0f}; branch[0].color = orange;
            branch[1].position = {leftX, childY - 20.0f}; branch[1].color = orange;
            branch[2].position = {cx, cy + boxH / 2.0f}; branch[2].color = cyan;
            branch[3].position = {rightX, childY - 20.0f}; branch[3].color = cyan;
            window.draw(branch);

            drawFormulaNode(window, font, node.children[0], leftX, childY, verticalStep, leftLimit, cx, orange, cyan);
            drawFormulaNode(window, font, node.children[1], rightX, childY, verticalStep, cx, rightLimit, orange, cyan);
        } else if (node.children.size() == 1) {
            float childY = cy + verticalStep;
            sf::VertexArray branch(sf::PrimitiveType::Lines, 2);
            branch[0].position = {cx, cy + boxH / 2.0f}; branch[0].color = cyan;
            branch[1].position = {cx, childY - 20.0f}; branch[1].color = cyan;
            window.draw(branch);
            drawFormulaNode(window, font, node.children[0], cx, childY, verticalStep, leftLimit, rightLimit, orange, cyan);
        }
    }

    void drawScrollableSemanticTree(sf::RenderWindow& window, const sf::Font& font,
                                   const std::vector<RuleInfo>& rules, float scrollY, float scrollX) {
        const sf::Color orange(255, 154, 77);
        const sf::Color cyan(103, 214, 255);

        float panelX = 0.0f;
        float panelY = 500.0f;
        float panelW = 760.0f;
        float panelH = 300.0f;

        sf::RectangleShape panel({panelW, panelH});
        panel.setPosition({panelX, panelY});
        panel.setFillColor(sf::Color(13, 27, 34, 230));
        panel.setOutlineColor(sf::Color(98, 141, 158, 170));
        panel.setOutlineThickness(2.0f);
        window.draw(panel);

        window.draw(makeText(font, "arbol semantico", 28, sf::Color(224, 233, 240), panelX + 20.0f, panelY + 12.0f, true));

        std::string formula = rules.empty() ? "p" : rules.front().formula;
        FormulaNode root = parseFormulaTree(formula);
        if (root.value.empty()) root.value = "p";

        const float horizontalScrollLimit = getTreeHorizontalScrollLimit(rules, panelW);
        const float treeDepth = static_cast<float>(getFormulaTreeDepth(root) - 1);
        const sf::Vector2u windowSize = window.getSize();
        sf::View treeView(sf::FloatRect(
            {panelX + scrollX - horizontalScrollLimit / 2.0f, panelY}, {panelW, panelH}));
        treeView.setViewport(sf::FloatRect(
            {panelX / static_cast<float>(windowSize.x), panelY / static_cast<float>(windowSize.y)},
            {panelW / static_cast<float>(windowSize.x), panelH / static_cast<float>(windowSize.y)}));
        window.setView(treeView);

        float baseX = panelX + panelW * 0.5f;
        float baseY = panelY + 70.0f - scrollY;
        const float treeHalfWidth = treeDepth * 150.0f + 50.0f;
        drawFormulaNode(window, font, root, baseX, baseY, 130.0f,
                baseX - treeHalfWidth, baseX + treeHalfWidth, orange, cyan);

        window.setView(window.getDefaultView());

        const float scrollLimit = getTreeScrollLimit(rules, panelH);
        const float trackHeight = panelH - 70.0f;
        sf::RectangleShape scrollbar({8.0f, trackHeight});
        scrollbar.setPosition({panelX + panelW - 16.0f, panelY + 50.0f});
        scrollbar.setFillColor(sf::Color(90, 125, 140, 120));
        window.draw(scrollbar);

        const float thumbHeight = scrollLimit > 0.0f
            ? std::max(36.0f, trackHeight * panelH / (panelH + scrollLimit))
            : trackHeight;
        const float thumbTravel = trackHeight - thumbHeight;
        const float thumbY = panelY + 50.0f + (scrollLimit > 0.0f ? thumbTravel * scrollY / scrollLimit : 0.0f);
        sf::RectangleShape thumb({8.0f, thumbHeight});
        thumb.setPosition({panelX + panelW - 16.0f, thumbY});
        thumb.setFillColor(sf::Color(255, 154, 77));
        window.draw(thumb);

        const float horizontalTrackWidth = panelW - 50.0f;
        sf::RectangleShape horizontalScrollbar({horizontalTrackWidth, 6.0f});
        horizontalScrollbar.setPosition({panelX + 20.0f, panelY + panelH - 14.0f});
        horizontalScrollbar.setFillColor(sf::Color(90, 125, 140, 120));
        window.draw(horizontalScrollbar);

        const float horizontalThumbWidth = horizontalScrollLimit > 0.0f
            ? std::max(40.0f, horizontalTrackWidth * panelW / (panelW + horizontalScrollLimit))
            : horizontalTrackWidth;
        const float horizontalThumbTravel = horizontalTrackWidth - horizontalThumbWidth;
        const float horizontalThumbX = panelX + 20.0f
            + (horizontalScrollLimit > 0.0f ? horizontalThumbTravel * scrollX / horizontalScrollLimit : 0.0f);
        sf::RectangleShape horizontalThumb({horizontalThumbWidth, 6.0f});
        horizontalThumb.setPosition({horizontalThumbX, panelY + panelH - 14.0f});
        horizontalThumb.setFillColor(sf::Color(103, 214, 255));
        window.draw(horizontalThumb);
    }
}

int main() {
    try {
        sf::Font font = loadFont();
        sf::RenderWindow window(sf::VideoMode({1600u, 900u}), "Arbol semantico - Entrada libre");
        window.setFramerateLimit(60);

        std::string inputText =
            "Si estudio logica y practico ejercicios, entonces comprendo las reglas y resuelvo problemas y explico mis respuestas y reviso cada resultado y corrijo los errores y avanzo al siguiente tema y mantengo una rutina diaria y descanso lo suficiente y llego preparado al examen.";

        bool textFocused = true;
        std::vector<RuleInfo> rules = parseInput(inputText);
        std::map<std::string, std::string> initialAtomMap;
        std::map<std::string, std::string> initialMeaningMap;
        int initialAtomIndex = 0;
        for (const auto& rule : rules) {
            parseProposition(rule.text, initialAtomMap, initialMeaningMap, initialAtomIndex);
        }
        std::vector<AtomInfo> atoms = buildAtomList(initialAtomMap, initialMeaningMap);
        float inputScrollY = 0.0f;
        float treeScrollY = 0.0f;
        float treeScrollX = 0.0f;

        sf::FloatRect textBoxRect(sf::Vector2f(60.0f, 150.0f), sf::Vector2f(720.0f, 220.0f));
        sf::FloatRect treeRect(sf::Vector2f(40.0f, 500.0f), sf::Vector2f(760.0f, 300.0f));
        treeScrollX = getTreeHorizontalScrollLimit(rules, treeRect.size.x) / 2.0f;
        sf::FloatRect buttonRect(sf::Vector2f(820.0f, 150.0f), sf::Vector2f(170.0f, 52.0f));
        sf::FloatRect rulesPanelRect(sf::Vector2f(820.0f, 210.0f), sf::Vector2f(640.0f, 260.0f));
        sf::FloatRect atomsPanelRect(sf::Vector2f(820.0f, 520.0f), sf::Vector2f(640.0f, 170.0f));

        while (window.isOpen()) {
            while (const auto event = window.pollEvent()) {
                if (event->is<sf::Event::Closed>()) {
                    window.close();
                }

                if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                    if (key->code == sf::Keyboard::Key::Escape) {
                        window.close();
                    }
                    if (textFocused && key->code == sf::Keyboard::Key::Enter) {
                        inputText += "\n";
                    }
                    if (textFocused && key->code == sf::Keyboard::Key::Backspace) {
                        if (!inputText.empty()) inputText.pop_back();
                    }
                    if (textFocused && key->control && key->code == sf::Keyboard::Key::V) {
                        inputText += sf::Clipboard::getString();
                    }
                    if (textFocused && key->control && key->code == sf::Keyboard::Key::C) {
                        sf::Clipboard::setString(inputText);
                    }
                }

                if (const auto* pressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                    sf::Vector2i pos = pressed->position;
                    if (isInside(window, textBoxRect, pos)) {
                        textFocused = true;
                    } else if (isInside(window, buttonRect, pos)) {
                        textFocused = false;
                        auto newRules = parseInput(inputText);
                        std::map<std::string, std::string> atomMap;
                        std::map<std::string, std::string> meaningMap;
                        std::vector<RuleInfo> tmpRules;
                        int nextIndex = 0;
                        for (const auto& rule : newRules) {
                            std::string formula = parseProposition(rule.text, atomMap, meaningMap, nextIndex);
                            tmpRules.push_back({rule.text, formula});
                        }
                        rules = tmpRules;
                        treeScrollY = std::min(treeScrollY, getTreeScrollLimit(rules, treeRect.size.y));
                        treeScrollX = getTreeHorizontalScrollLimit(rules, treeRect.size.x) / 2.0f;
                        atoms.clear();
                        for (const auto& [phrase, symbol] : atomMap) {
                            atoms.push_back({symbol, phrase, true});
                        }
                    } else {
                        textFocused = false;
                    }
                }

                if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>()) {
                    if (isInside(window, textBoxRect, wheel->position)) {
                        std::vector<std::string> lines = wrapTextToLines(inputText, font, 28U, textBoxRect.size.x - 30.0f);
                        float lineHeight = 32.0f;
                        float maxScroll = std::max(0.0f, static_cast<float>(lines.size()) * lineHeight - (textBoxRect.size.y - 20.0f));
                        inputScrollY += wheel->delta * 24.0f;
                        if (inputScrollY < 0.0f) inputScrollY = 0.0f;
                        if (inputScrollY > maxScroll) inputScrollY = maxScroll;
                    }

                    if (isInside(window, treeRect, wheel->position)) {
                        const bool shiftHeld = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift)
                            || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RShift);
                        if (wheel->wheel == sf::Mouse::Wheel::Horizontal || shiftHeld) {
                            treeScrollX -= wheel->delta * 30.0f;
                            const float horizontalLimit = getTreeHorizontalScrollLimit(rules, treeRect.size.x);
                            treeScrollX = std::clamp(treeScrollX, 0.0f, horizontalLimit);
                        } else {
                            treeScrollY -= wheel->delta * 30.0f;
                            const float verticalLimit = getTreeScrollLimit(rules, treeRect.size.y);
                            treeScrollY = std::clamp(treeScrollY, 0.0f, verticalLimit);
                        }
                    }
                }

                if (const auto* textEvent = event->getIf<sf::Event::TextEntered>()) {
                    if (textFocused && textEvent->unicode >= 32 && textEvent->unicode != 127) {
                        std::string utf8Char;
                        uint32_t cp = static_cast<uint32_t>(textEvent->unicode);
                        if (cp == 0xD1 || cp == 0xF1 || cp > 127U) {
                            appendUtf8Codepoint(utf8Char, cp);
                            inputText += utf8Char;
                        } else if (cp >= 32U && cp < 127U) {
                            utf8Char.push_back(static_cast<char>(cp));
                            inputText += utf8Char;
                        }
                    }
                }
            }

            window.clear(sf::Color(6, 17, 25));

            sf::VertexArray grid(sf::PrimitiveType::Lines, 2 * (1600 / 30 + 900 / 30 + 2));
            int index = 0;
            for (int x = 0; x <= 1600; x += 30) {
                grid[index].position = {float(x), 0.0f}; grid[index].color = sf::Color(90, 120, 142, 18); ++index;
                grid[index].position = {float(x), 900.0f}; grid[index].color = sf::Color(90, 120, 142, 18); ++index;
            }
            for (int y = 0; y <= 900; y += 30) {
                grid[index].position = {0.0f, float(y)}; grid[index].color = sf::Color(90, 120, 142, 18); ++index;
                grid[index].position = {1600.0f, float(y)}; grid[index].color = sf::Color(90, 120, 142, 18); ++index;
            }
            window.draw(grid);

            window.draw(makeText(font, "SYS.EXP // MOTOR DE INFERENCIA", 18, sf::Color(255, 154, 77), 28.0f, 18.0f, true));
            window.draw(makeText(font, "PRSET_7B  00:42:00", 18, sf::Color(255, 154, 77), 1270.0f, 18.0f, true));
            window.draw(makeText(font, "INPUT DE REGLAS", 54, sf::Color(228, 233, 240), 40.0f, 50.0f, true));

            sf::RectangleShape box(textBoxRect.size);
            box.setPosition(textBoxRect.position);
            box.setFillColor(sf::Color(12, 23, 31));
            box.setOutlineColor(textFocused ? sf::Color(111, 211, 255) : sf::Color(116, 146, 160));
            box.setOutlineThickness(2.0f);
            window.draw(box);

            std::vector<std::string> inputLines = wrapTextToLines(inputText, font, 28U, textBoxRect.size.x - 30.0f);
            float inputLineHeight = 32.0f;
            float inputMaxScroll = std::max(0.0f, static_cast<float>(inputLines.size()) * inputLineHeight - (textBoxRect.size.y - 18.0f));
            if (inputScrollY > inputMaxScroll) inputScrollY = inputMaxScroll;

            int startLine = static_cast<int>(inputScrollY / inputLineHeight);
            int maxVisibleLines = static_cast<int>((textBoxRect.size.y - 16.0f) / inputLineHeight) + 1;
            for (int idx = startLine; idx < static_cast<int>(inputLines.size()) && idx < startLine + maxVisibleLines; ++idx) {
                sf::Text lineText(font, inputLines[idx], 28U);
                lineText.setPosition({textBoxRect.position.x + 20.0f,
                                      textBoxRect.position.y + 18.0f + (idx - startLine) * inputLineHeight - inputScrollY});
                lineText.setFillColor(sf::Color(232, 239, 244));
                window.draw(lineText);
            }

            if (textFocused) {
                sf::Vector2f cursorPos = getCursorPosition(inputText, font, 28U, textBoxRect.size.x - 40.0f);
                sf::RectangleShape cursor({4.0f, 30.0f});
                cursor.setPosition({textBoxRect.position.x + 20.0f + cursorPos.x,
                                    textBoxRect.position.y + 20.0f + cursorPos.y - inputScrollY});
                cursor.setFillColor(sf::Color(255, 154, 77));
                window.draw(cursor);
            }

            sf::RectangleShape inputScrollBar({8.0f, 150.0f});
            inputScrollBar.setPosition({textBoxRect.position.x + textBoxRect.size.x - 14.0f, textBoxRect.position.y + 16.0f});
            inputScrollBar.setFillColor(sf::Color(90, 125, 140, 120));
            window.draw(inputScrollBar);
            if (inputMaxScroll > 0.0f) {
                float thumbH = std::max(30.0f, 150.0f * (textBoxRect.size.y - 16.0f) / (inputMaxScroll + textBoxRect.size.y - 16.0f));
                float thumbY = textBoxRect.position.y + 16.0f + (150.0f - thumbH) * (inputScrollY / inputMaxScroll);
                sf::RectangleShape inputThumb({8.0f, thumbH});
                inputThumb.setPosition({textBoxRect.position.x + textBoxRect.size.x - 14.0f, thumbY});
                inputThumb.setFillColor(sf::Color(255, 154, 77));
                window.draw(inputThumb);
            }

            sf::RectangleShape button(buttonRect.size);
            button.setPosition(buttonRect.position);
            button.setFillColor(sf::Color(14, 30, 38));
            button.setOutlineColor(sf::Color(255, 154, 77));
            button.setOutlineThickness(2.0f);
            window.draw(button);
            window.draw(makeText(font, "GENERAR", 28, sf::Color(255, 154, 77), buttonRect.position.x + 20.0f, buttonRect.position.y + 10.0f, true));

            sf::RectangleShape rulesPanel(rulesPanelRect.size);
            rulesPanel.setPosition(rulesPanelRect.position);
            rulesPanel.setFillColor(sf::Color(12, 24, 32, 220));
            rulesPanel.setOutlineColor(sf::Color(98, 141, 158, 170));
            rulesPanel.setOutlineThickness(2.0f);
            window.draw(rulesPanel);

            window.draw(makeText(font, "reglas detectadas", 28, sf::Color(220, 232, 240), 845.0f, 228.0f, true));
            for (size_t i = 0; i < rules.size() && i < 5; ++i) {
                sf::RectangleShape ruleBox({560.0f, 52.0f});
                ruleBox.setPosition({845.0f, 270.0f + i * 58.0f});
                ruleBox.setFillColor(sf::Color(19, 33, 40));
                ruleBox.setOutlineColor(sf::Color(100, 145, 162, 170));
                ruleBox.setOutlineThickness(1.5f);
                window.draw(ruleBox);
                drawWrappedText(window, font, "R" + std::to_string(i + 1) + ": " + rules[i].formula,
                                20, 860.0f, 280.0f + i * 58.0f, 520.0f,
                                sf::Color(118, 214, 245), 20.0f, true);
            }

            sf::RectangleShape atomsPanel(atomsPanelRect.size);
            atomsPanel.setPosition(atomsPanelRect.position);
            atomsPanel.setFillColor(sf::Color(12, 24, 32, 220));
            atomsPanel.setOutlineColor(sf::Color(98, 141, 158, 170));
            atomsPanel.setOutlineThickness(2.0f);
            window.draw(atomsPanel);
            window.draw(makeText(font, "atomos", 26, sf::Color(220, 232, 240), 845.0f, 535.0f, true));

            for (size_t i = 0; i < atoms.size() && i < 4; ++i) {
                sf::RectangleShape atomBox({145.0f, 94.0f});
                atomBox.setPosition({845.0f + i * 150.0f, 565.0f});
                atomBox.setFillColor(sf::Color(23, 34, 38));
                atomBox.setOutlineColor(sf::Color(120, 210, 255));
                atomBox.setOutlineThickness(1.5f);
                window.draw(atomBox);

                std::string atomLabel = atoms[i].symbol + " = " + atoms[i].meaning;
                drawWrappedText(window, font, atomLabel, 17, 860.0f + i * 150.0f, 578.0f, 125.0f,
                                sf::Color(230, 236, 240), 18.0f);
            }

            drawScrollableSemanticTree(window, font, rules, treeScrollY, treeScrollX);

            sf::RectangleShape footer({1560.0f, 2.0f});
            footer.setPosition({20.0f, 845.0f});
            footer.setFillColor(sf::Color(110, 150, 170, 140));
            window.draw(footer);
            window.draw(makeText(font, "LOGICA PROPOSICIONAL   ARBOLES SEMANTICOS   BASE DE CONOCIMIENTO", 20,
                                 sf::Color(165, 178, 189), 420.0f, 860.0f));
            window.display();
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}

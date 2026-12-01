// SPDX-FileCopyrightText: 2026 Reion Wong <reionwong@gmail.com>
// SPDX-License-Identifier: BSD-3-Clause

#pragma once

#include "base/signal.h"
#include "ui/scroll_view.h"

#include <vector>

class ChartCard;
class InfoRow;
class ListCard;
class Monitor;
class SectionLabel;
struct Gpu;

namespace dot::ui {
class Column;
class ColumnLayout;
class GridLayout;
class Label;
class ProgressBar;
} // namespace dot::ui

// A resource's chart and details: CPU (1), memory (2), network (3), disks (4)
// or one GPU (5 and on, in the order of Metrics::gpus).
class ResourcePage : public dot::ui::ScrollView
{
public:
    ResourcePage(Monitor& monitor, int page);

    void setPage(int page);
    int page() const { return m_page; }

protected:
    void layout() override;

private:
    struct Section
    {
        dot::ui::ColumnLayout* column = nullptr;
        SectionLabel* title = nullptr;
        ListCard* card = nullptr;
        dot::ui::ProgressBar* usage = nullptr;
        std::vector<InfoRow*> rows;
    };
    struct Tile;

    void rebuild();
    // The page's GPU, while it is listed.
    const Gpu* gpu() const;
    void update();
    void updateChart();
    Section addSection(dot::ui::View* parent, size_t rows);
    dot::ui::Label* addHeading(const char* text);

    Monitor& m_monitor;
    int m_page;
    dot::ui::Column* m_content;
    // As the Qt version's ColumnLayout, inside the scrolled margins.
    dot::ui::ColumnLayout* m_layout;
    ChartCard* m_chart = nullptr;
    dot::ui::GridLayout* m_cores = nullptr;
    std::vector<Tile*> m_tiles;
    ListCard* m_card = nullptr;
    std::vector<Section> m_sections;
    std::vector<Section> m_volumes;
    size_t m_built[3] = {0, 0, 0};
    dot::base::Subscription m_updated;
};

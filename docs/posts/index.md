# 文章

由 `studylog blog new <slug>` 在 `docs/posts/` 下生成的草稿可列于此。每新增一篇 `<slug>.md`，请在仓库根目录的 `mkdocs.yml` 里 `nav` → `文章` 下增加一项，例如：

```yaml
  - 文章:
      - posts/index.md
      - 我的文章标题: posts/my-slug.md
```

本地预览：`mkdocs serve`。

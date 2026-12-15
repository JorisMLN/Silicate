# Connecting Claude Code to the Unreal Editor (Unreal MCP)

Epic ships an **official MCP server** inside the editor (plugin **Unreal MCP**, status **Experimental**). Once connected, Claude Code running on your PC can act on the open editor (inspect the level, call editor tools) instead of only editing text files. This is the only way an agent can touch what lives in binary assets, so use it with care: see "Safety" below.

Sources: [Unreal MCP in Unreal Editor](https://dev.epicgames.com/documentation/unreal-engine/unreal-mcp-in-unreal-editor) (Epic docs, 5.9 page).

## What is already prepared in the repo

- `.mcp.json` at the repository root declares the server `unreal-mcp` (HTTP, `http://127.0.0.1:8000/mcp`). It is the same content the editor generates itself, so it is safe to commit.
- `CLAUDE.md` mentions it.
- `Silicate.uproject` is **not** modified (see "Unverified" below).

## Steps to finish (on the PC, ~10 min)

1. **Open the editor** on `Silicate.uproject` (UE 5.9).
2. **Check the plugins**: *Edit > Plugins*.
   - **Unreal MCP**: should be ticked (Epic says it is on by default).
   - **All Toolsets**: tick it. Without it the server runs but exposes **no tools**. *Toolset Registry* enables itself.
   - Restart the editor when asked. Then commit the change to `Silicate.uproject` that the editor makes (it is the right way to record the plugin names).
3. **Check the server settings**: *Edit > Project Settings > Agentic Workflows > Model Context Protocol* (confirmed on a 5.9 install, French UI: *Flux de travail agentiques > Model Context Protocol*; saved in `Config/DefaultGame.ini`). The panel shows two groups, **Serveur MCP** (*MCP Server*) and **Instructions**: click the arrow of *Serveur MCP* to expand it, the port, URL path and auto-start options are inside.
   - **There is no "toolsets" option in this panel.** The toolsets come from plugins: step 2 (*All Toolsets*) is the only place to enable them.
   - *Auto Start Server*: if it is not ticked, tick it, or type `ModelContextProtocol.StartServer` in the editor console (Cmd bar at the bottom of the Output Log).
   - Port `8000`, URL path `/mcp`: these defaults match `.mcp.json`. If you change one, regenerate the config (next step).
4. **Config for Claude Code**: `.mcp.json` is already there. If the editor's own version differs, you can regenerate it with the console command `ModelContextProtocol.GenerateClientConfig ClaudeCode` and compare (`git diff`).
5. **Start Claude Code from the repository root** (it only reads `.mcp.json` from the folder it is launched in), with the editor open:
   ```powershell
   cd D:\.BlueLavenderSoftware\Silicate
   claude
   ```
   Approve the `unreal-mcp` server on first use.
6. **Check**: in Claude Code type `/mcp`: `unreal-mcp` must be *connected*. Then ask for something harmless: "list the toolsets of the Unreal editor".

### Optional: Epic's Claude Code plugin

Epic publishes the plugin [unreal-engine-skills-for-claude-code](https://github.com/EpicGames/unreal-engine-skills-for-claude-code-plugin) (MIT) in Anthropic's official marketplace. It teaches Claude how to use the editor tools (actors, Blueprints, materials, tests...). It does **not** ship a `.mcp.json`, so the one in the repo is still needed. In Claude Code:

```
/plugin marketplace add anthropics/claude-plugins-official   (only if the marketplace is missing)
/plugin install unreal-engine-skills-for-claude-code@claude-plugins-official
```

Its startup hook needs a bash shell on PATH (Git Bash or WSL); without it the MCP tools still work. We have not added it to `.claude/settings.json` (`enabledPlugins`): install it locally first, then decide.

If you prefer the command line over the file: `claude mcp add --transport http unreal-mcp http://127.0.0.1:8000/mcp`.

## How it behaves

- The editor must be open and the server started; otherwise the server shows as failed in `/mcp` (normal).
- By default the server exposes 3 meta-tools (`list_toolsets`, `describe_toolset`, `call_tool`) because *Enable Tool Search* is on, rather than hundreds of tools at once.
- Calls run one at a time on the editor's main thread: a modal dialog open in the editor blocks them.

## Safety

- **No authentication.** The server only listens on `127.0.0.1`, but any program running under your Windows account can talk to it. Do not widen the bind address (`DefaultBindAddress`) or add *Additional Allowed Origins*.
- The toolsets can run arbitrary Python in the editor. Keep Claude Code's **per-tool approvals on**; Epic advises against `--dangerously-skip-permissions` with this plugin.
- Binary assets (`Content/`) are still protected by our `.claude/settings.json` rule for file edits, but **MCP calls bypass that rule**: the editor does the edit, not Claude's file tool. Review what Claude does, and commit often so `git`/LFS can undo it.
- Analytics are on by default; disable with the console command `ModelContextProtocol.EnableAnalytics 0` if you want.
- Experimental: APIs and data formats may change in any engine update.

## Unverified (could not be checked from the cloud, to confirm on the PC)

- The exact `.uproject` entries for the plugins (Epic's plugin README names them `ModelContextProtocol` and `AllToolsets`, but this was not checked in an engine install), hence no manual edit of `Silicate.uproject`: enable them in the UI and commit.
- Whether *Auto Start Server* is really on by default in 5.9 on your install (Epic's 5.9 page says yes; a third-party article on 5.8.3 said no).
- The plugin's version and install command come from its README (a stored copy, not tested).
- The `.mcp.json` file is written from Epic's documented format, not generated by the editor.

## Next step once it works

Decide with Jo which tasks Claude may do through the editor (e.g. read-only inspection first), then write it in `docs/decisions/` (an ADR).

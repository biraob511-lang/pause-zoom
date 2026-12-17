{
	"geode": "6.0.0",
	"gd": { "win": "2.2091" },
	"id": "gamer.ctrl-jump",
	"name": "Extra Keys",
	"version": "1.1.0",
	"developer": "gamer",
	"description": "Permite usar teclas que o jogo não deixa configurar (Ctrl, Shift, Alt, Caps Lock, Tab, botões do mouse...) para pular, andar, pausar, reiniciar e mais.",
	"tags": ["enhancement", "utility", "offline"],
	"settings": {
		"jump-p1": { "name": "Jump P1", "description": "Pulo do jogador 1", "type": "string", "default": "Left Ctrl", "one-of": ["None","Left Ctrl","Right Ctrl","Left Shift","Right Shift","Left Alt","Right Alt","Caps Lock","Tab","Menu Key","Scroll Lock","Pause Break","Num Lock","Mouse Middle","Mouse 4","Mouse 5"] },
		"jump-p2": { "name": "Jump P2", "description": "Pulo do jogador 2", "type": "string", "default": "None", "one-of": ["None","Left Ctrl","Right Ctrl","Left Shift","Right Shift","Left Alt","Right Alt","Caps Lock","Tab","Menu Key","Scroll Lock","Pause Break","Num Lock","Mouse Middle","Mouse 4","Mouse 5"] },
		"left-p1": { "name": "Move Left P1", "description": "Andar para a esquerda (jogador 1, plataforma)", "type": "string", "default": "None", "one-of": ["None","Left Ctrl","Right Ctrl","Left Shift","Right Shift","Left Alt","Right Alt","Caps Lock","Tab","Menu Key","Scroll Lock","Pause Break","Num Lock","Mouse Middle","Mouse 4","Mouse 5"] },
		"right-p1": { "name": "Move Right P1", "description": "Andar para a direita (jogador 1, plataforma)", "type": "string", "default": "None", "one-of": ["None","Left Ctrl","Right Ctrl","Left Shift","Right Shift","Left Alt","Right Alt","Caps Lock","Tab","Menu Key","Scroll Lock","Pause Break","Num Lock","Mouse Middle","Mouse 4","Mouse 5"] },
		"left-p2": { "name": "Move Left P2", "description": "Andar para a esquerda (jogador 2, plataforma)", "type": "string", "default": "None", "one-of": ["None","Left Ctrl","Right Ctrl","Left Shift","Right Shift","Left Alt","Right Alt","Caps Lock","Tab","Menu Key","Scroll Lock","Pause Break","Num Lock","Mouse Middle","Mouse 4","Mouse 5"] },
		"right-p2": { "name": "Move Right P2", "description": "Andar para a direita (jogador 2, plataforma)", "type": "string", "default": "None", "one-of": ["None","Left Ctrl","Right Ctrl","Left Shift","Right Shift","Left Alt","Right Alt","Caps Lock","Tab","Menu Key","Scroll Lock","Pause Break","Num Lock","Mouse Middle","Mouse 4","Mouse 5"] },
		"pause": { "name": "Pause", "description": "Pausa a fase", "type": "string", "default": "None", "one-of": ["None","Left Ctrl","Right Ctrl","Left Shift","Right Shift","Left Alt","Right Alt","Caps Lock","Tab","Menu Key","Scroll Lock","Pause Break","Num Lock","Mouse Middle","Mouse 4","Mouse 5"] },
		"restart": { "name": "Restart", "description": "Reinicia a fase (ou volta ao último checkpoint no modo prática)", "type": "string", "default": "None", "one-of": ["None","Left Ctrl","Right Ctrl","Left Shift","Right Shift","Left Alt","Right Alt","Caps Lock","Tab","Menu Key","Scroll Lock","Pause Break","Num Lock","Mouse Middle","Mouse 4","Mouse 5"] },
		"practice": { "name": "Toggle Practice", "description": "Liga ou desliga o modo prática", "type": "string", "default": "None", "one-of": ["None","Left Ctrl","Right Ctrl","Left Shift","Right Shift","Left Alt","Right Alt","Caps Lock","Tab","Menu Key","Scroll Lock","Pause Break","Num Lock","Mouse Middle","Mouse 4","Mouse 5"] },
		"place-checkpoint": { "name": "Place Checkpoint", "description": "Coloca um checkpoint no modo prática", "type": "string", "default": "None", "one-of": ["None","Left Ctrl","Right Ctrl","Left Shift","Right Shift","Left Alt","Right Alt","Caps Lock","Tab","Menu Key","Scroll Lock","Pause Break","Num Lock","Mouse Middle","Mouse 4","Mouse 5"] },
		"remove-checkpoint": { "name": "Remove Checkpoint", "description": "Remove o último checkpoint no modo prática", "type": "string", "default": "None", "one-of": ["None","Left Ctrl","Right Ctrl","Left Shift","Right Shift","Left Alt","Right Alt","Caps Lock","Tab","Menu Key","Scroll Lock","Pause Break","Num Lock","Mouse Middle","Mouse 4","Mouse 5"] }
	}
}

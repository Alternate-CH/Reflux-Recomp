extends Control

@onready var background: ColorRect = $Background
@onready var preview_sprite: TextureRect = $CenterBox/PreviewSprite
@onready var status_label: Label = $CenterBox/StatusLabel

func _ready() -> void:
	if OS.get_name() == "Android":
		OS.request_permissions()

	var result := ByoaGate.verify()
	if not result["ok"]:
		background.color = Color(0.37, 0.07, 0.11, 1.0)
		status_label.text = result["error"]
		return

	var asset_root: String = result["root"]
	var test_png := asset_root.path_join("test.png")
	if FileAccess.file_exists(test_png):
		var img := Image.load_from_file(test_png)
		if img != null and not img.is_empty():
			preview_sprite.texture = ImageTexture.create_from_image(img)
			status_label.text = ""
			return

	status_label.text = "BYOA gate passed!\nAsset root: %s\n(Place test.png here to preview)" % asset_root

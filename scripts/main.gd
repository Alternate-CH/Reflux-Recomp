extends Control

@onready var background: ColorRect = $Background
@onready var preview_sprite: TextureRect = $CenterBox/PreviewSprite
@onready var byoa_panel: VBoxContainer = $CenterBox/ByoaPanel
@onready var status_label: Label = $CenterBox/ByoaPanel/StatusLabel
@onready var import_button: Button = $CenterBox/ByoaPanel/ImportButton
@onready var fallback_dialog: FileDialog = $FallbackFileDialog

func _ready() -> void:
	import_button.pressed.connect(_on_import_pressed)
	fallback_dialog.file_selected.connect(_on_file_selected)
	fallback_dialog.access = FileDialog.ACCESS_FILESYSTEM
	if OS.get_name() == "Android" and DirAccess.dir_exists_absolute("/sdcard/Download"):
		fallback_dialog.current_dir = "/sdcard/Download"
	_refresh_state()

func _refresh_state() -> void:
	var result := ByoaGate.verify()
	if not result["ok"]:
		background.color = Color(0.37, 0.07, 0.11, 1.0)
		byoa_panel.visible = true
		import_button.visible = true
		preview_sprite.visible = false
		status_label.text = result["error"]
		return

	background.color = Color(0.0705882, 0.0627451, 0.0941176, 1.0)
	import_button.visible = false
	var asset_root: String = result["root"]
	var test_png := asset_root.path_join("test.png")
	if FileAccess.file_exists(test_png):
		var img := Image.load_from_file(ProjectSettings.globalize_path(test_png))
		if img != null and not img.is_empty():
			preview_sprite.texture = ImageTexture.create_from_image(img)
			preview_sprite.visible = true
			byoa_panel.visible = false
			return

	byoa_panel.visible = true
	preview_sprite.visible = false
	status_label.text = "BYOA gate passed!\nImported to: %s" % ProjectSettings.globalize_path(asset_root)

func _on_import_pressed() -> void:
	var start_dir := ""
	if OS.get_name() == "Android" and DirAccess.dir_exists_absolute("/sdcard/Download"):
		start_dir = "/sdcard/Download"

	if DisplayServer.has_feature(DisplayServer.FEATURE_NATIVE_DIALOG_FILE):
		DisplayServer.file_dialog_show(
			"Select your BYOA zip file",
			start_dir,
			"",
			false,
			DisplayServer.FILE_DIALOG_MODE_OPEN_FILE,
			PackedStringArray(["*.zip ; BYOA Asset Archive"]),
			_on_native_dialog_closed
		)
	else:
		fallback_dialog.popup_centered()

func _on_native_dialog_closed(status: bool, selected_paths: PackedStringArray, _selected_filter_index: int) -> void:
	if status and selected_paths.size() > 0:
		_on_file_selected(selected_paths[0])

func _on_file_selected(path: String) -> void:
	status_label.text = "Importing..."
	var res := ByoaGate.import_zip(path)
	if not res["ok"]:
		status_label.text = res["error"]
		return
	_refresh_state()

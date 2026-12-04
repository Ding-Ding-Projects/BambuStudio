// Model and print-profile descriptions are separate 3MF metadata fields.
function sanitizeDescription(html) {
  return DOMPurify.sanitize(html || '', { USE_PROFILES: { html: true } });
}

function descriptionLanguage() {
  const supported = ['zh-CN', 'zh-TW', 'zh-HK', 'ja', 'it', 'fr-FR', 'de',
    'hu-HU', 'es', 'sv-SE', 'cs', 'nl', 'uk', 'ru', 'tr', 'pt-BR', 'ko-KR', 'pl'];
  let requested = GetQueryString('lang');
  try {
    requested ||= localStorage.getItem(typeof LANG_COOKIE_NAME === 'undefined' ? 'BambuWebLang' : LANG_COOKIE_NAME);
  } catch (_) { /* Storage may be unavailable inside a web view. */ }
  const tag = (requested || navigator.language || 'en').replace(/_/g, '-').toLowerCase();
  if (tag.startsWith('yue')) return 'zh-HK';
  return supported.find(language => language.toLowerCase() === tag)
    || supported.find(language => language.split('-')[0] === tag.split('-')[0]) || 'en';
}

function mountDescription(selector, ready) {
  const dark = window.matchMedia('(prefers-color-scheme: dark)').matches;
  tinymce.init({
    selector,
    base_url: '../include/tinymce',
    suffix: '.min',
    license_key: 'gpl',
    language: descriptionLanguage(),
    skin: dark ? 'oxide-dark' : 'oxide',
    content_css: dark ? 'dark' : 'default',
    plugins: 'lists link help',
    toolbar: 'blocks | bold italic underline | alignleft aligncenter alignright alignjustify | bullist numlist link | undo redo help',
    toolbar_mode: 'sliding',
    menubar: false,
    promotion: false,
    branding: false,
    convert_urls: false,
    height: 310,
    init_instance_callback: ready
  });
}

mountDescription('#editor', editor => {
  window.projectEditor = editor;
  setProjectDescription();
});
mountDescription('#profile-editor', editor => {
  window.profileEditor = editor;
  setProfileDescription();
});
